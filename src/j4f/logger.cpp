/*
	"Just4Fun" Vice City: Multiplayer (VC:MP) 0.4 server
	https://github.com/sfwidde/Just4Fun-04

	Copyright (C) 2026  sfwidde (Kelvin)

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "logger.hpp"
#include <stdlib.h>
#include <errno.h>
#include <util/string.hpp>
#include <stdarg.h>
#ifdef OS_WINDOWS
#include <windows.h>
#endif

Logger::Logger()
{
	// Acknowledge when the session began
	m_sessionBeginTimestamp = time();
	int x = m_sessionBeginDateTime.Get(m_sessionBeginTimestamp);
	if (x != DATETIME_SUCCESS)
	{
		fprintf(stderr, "Failed to retrieve current date and time for this session (%d).\n", x);
		exit(EXIT_FAILURE);
	}

	// Attempt to open the log file
	char logFileName[sizeof(LOGS_DIRECTORY) + MAX_DATETIME_DATE + sizeof(LOG_FILE_EXTENSION) - 2];
	sprintf(logFileName, LOGS_DIRECTORY "%s" LOG_FILE_EXTENSION, m_sessionBeginDateTime.date);
	errno = 0;
	m_logFile = fopen(logFileName, "a");
	if (!m_logFile)
	{
		fprintf(stderr, "Unable to open this session's log file '%s': %s.\n", logFileName, strerror(errno));
		exit(EXIT_FAILURE);
	}

	// Log session details
	fprintf(m_logFile, "%s\n_____________________\n", m_sessionBeginDateTime.iso8601);
	fflush(m_logFile);
	m_bufferedMessageCount = 0;
}

Logger::~Logger()
{
	// Log even more session details
	time_t sessionEndTimestamp = time();
	DateTime sessionEndDateTime;
	fprintf(m_logFile, "_________________________________\n> Startup: %s\n", m_sessionBeginDateTime.iso8601);
	if (sessionEndDateTime.Get(sessionEndTimestamp) == DATETIME_SUCCESS)
	{
		fprintf(m_logFile, "> Shutdown: %s\n", sessionEndDateTime.iso8601);
	}
	if (TIME_SUCCESS(sessionEndTimestamp))
	{
		char elapsedTime[SECONDS_BUFFER_SIZE];
		ConvertSeconds(elapsedTime, SECONDS_BUFFER_SIZE, (uint32_t)difftime(sessionEndTimestamp, m_sessionBeginTimestamp));
		fprintf(m_logFile, "> Uptime: %s\n", elapsedTime);
	}
	fputs("\n\n\n", m_logFile);

	// (Auto) flush and close
	fclose(m_logFile);
}

void Logger::LogMessage(LogMessageType messageType, const char* functionName, const char* fileName, int line, const char* format, ...)
{
	// Set up variadic arguments for both the console and the log file
	va_list streamArgs;
	va_list logFileArgs;
	va_start(streamArgs, format);
	va_copy(logFileArgs, streamArgs);

	// Attempt to retrieve current date and time for more verbosity
	DateTime currentDateTime;
	if (currentDateTime.Get() != DATETIME_SUCCESS)
	{
		// Not so severe to the point we have to abort function's execution
		// so just fill it with garbage values
		strcpy(currentDateTime.iso8601, "????-??-?? (??:??:??)");
	}

	bool isError = (messageType == LOG_ERROR);
	if (isError)
	{
		// Log additional details when it comes to error messages for debugging purposes
	#ifdef OS_WINDOWS
		const char* theFileName = strrchr(fileName, '\\');
	#else
		const char* theFileName = strrchr(fileName, '/');
	#endif
		fprintf(m_logFile, "<%s, %d; @%s()> ", theFileName ? (theFileName + 1) : fileName, line, functionName);
	}
	fprintf(m_logFile, "%s: ", currentDateTime.iso8601);
	vfprintf(m_logFile, format, logFileArgs);
	fputc('\n', m_logFile);
	va_end(logFileArgs);
	// Flush if:
	// - message is an error message, or
	// - too many messages have been buffered already (informational messages
	// can be very recurrent so it is not affordable to flush every time
	// such messages are sent)
	if (isError || ((++m_bufferedMessageCount) >= MAX_BUFFERED_LOG_MESSAGES))
	{
		fflush(m_logFile);
		m_bufferedMessageCount = 0;
	}

	/* Handle(s) to the standard stream we are outputting to */
	FILE* stream;
#ifdef OS_WINDOWS
	DWORD streamHandleType;
#endif
	// Informational message
#ifdef DEBUG_BUILD
	if (messageType == LOG_INFO || messageType == LOG_DEBUG)
#else
	if (messageType == LOG_INFO)
#endif
	{
		stream = stdout;
	#ifdef OS_WINDOWS
		streamHandleType = STD_OUTPUT_HANDLE;
	#endif
	}
	// Warning/error message
	else
	{
		stream = stderr;
	#ifdef OS_WINDOWS
		streamHandleType = STD_ERROR_HANDLE;
	#endif
	}

#ifdef OS_WINDOWS
	// Attempt to retrieve console's current color state so we can restore it later
	HANDLE streamHandle = GetStdHandle(streamHandleType);
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	if (!streamHandle || streamHandle == INVALID_HANDLE_VALUE ||
		!GetConsoleScreenBufferInfo(streamHandle, &csbi))
	{
		fprintf(stream, "%s: ", currentDateTime.iso8601);
		vfprintf(stream, format, streamArgs);
		fputc('\n', stream);
		va_end(streamArgs);
		return;
	}

	// https://learn.microsoft.com/en-us/windows/console/console-screen-buffers#character-attributes
	static constexpr WORD messageTagColorAttributes[] =
	{
		FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY,  // LOG_INFO: Bright magenta
	#ifdef DEBUG_BUILD
		FOREGROUND_BLUE | FOREGROUND_INTENSITY,                   // LOG_DEBUG: Bright blue
	#endif
		FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY, // LOG_WARNING: Bright yellow
		FOREGROUND_RED | FOREGROUND_INTENSITY                     // LOG_ERROR: Bright red
	};

	// Color message tag accordingly
	SetConsoleTextAttribute(streamHandle, messageTagColorAttributes[messageType]);
	fprintf(stream, "%s:", currentDateTime.iso8601);
	// Reset console's color to its initial state and output our message afterwards
	SetConsoleTextAttribute(streamHandle, csbi.wAttributes);
	fputc(' ', stream);
	vfprintf(stream, format, streamArgs);
	fputc('\n', stream);
#else
	// https://en.wikipedia.org/wiki/ANSI_escape_code#3-bit_and_4-bit
	static constexpr int messageTagColorCodes[] =
	{
		95, // LOG_INFO: Bright magenta
	#ifdef DEBUG_BUILD
		94, // LOG_DEBUG: Bright blue
	#endif
		93, // LOG_WARNING: Bright yellow
		91  // LOG_ERROR: Bright red
	};

	fprintf(stream, "\x1B[%dm%s:\x1B[m ", messageTagColorCodes[messageType], currentDateTime.iso8601);
	vfprintf(stream, format, streamArgs);
	fputc('\n', stream);
#endif

	va_end(streamArgs);
}
