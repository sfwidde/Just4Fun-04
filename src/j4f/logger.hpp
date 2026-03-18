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

#pragma once

#include <util/io.hpp>
#include <util/time.hpp>

#define LOGS_DIRECTORY            "logs/"
#define LOG_FILE_EXTENSION        ".log"
#define MAX_BUFFERED_LOG_MESSAGES 100 /* Max. number of buffered log messages before actually writing them to disk */

#define LOG_INFO(format, ...)    (logger->LogMessage(LOG_INFO,    nullptr,  nullptr,  0,        (format), ##__VA_ARGS__))
#ifdef DEBUG_BUILD
#define LOG_DEBUG(format, ...)   (logger->LogMessage(LOG_DEBUG,   nullptr,  nullptr,  0,        (format), ##__VA_ARGS__))
#else
#define LOG_DEBUG(format, ...)   ((void)0)
#endif
#define LOG_WARNING(format, ...) (logger->LogMessage(LOG_WARNING, nullptr,  nullptr,  0,        (format), ##__VA_ARGS__))
#define LOG_ERROR(format, ...)   (logger->LogMessage(LOG_ERROR,   __func__, __FILE__, __LINE__, (format), ##__VA_ARGS__))

enum LogMessageType
{
	LOG_INFO,
#ifdef DEBUG_BUILD
	LOG_DEBUG,
#endif
	LOG_WARNING,
	LOG_ERROR
};

extern class Logger
{
private:
	FILE*    m_logFile;
public:
	time_t   m_sessionBeginTimestamp;
private:
	int      m_bufferedMessageCount;
	DateTime m_sessionBeginDateTime;

public:
	Logger();
	~Logger();

	// DO NOT CALL DIRECTLY! USE LOG_* MACROS INSTEAD
	void LogMessage(LogMessageType messageType, const char* functionName, const char* fileName, int line, const char* format, ...);
} *logger;
