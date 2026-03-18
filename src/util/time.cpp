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

#include <util/time.hpp>
#include <util/io.hpp>
#include <inttypes.h>
#ifdef OS_WINDOWS
#include <windows.h>
#else
#include <unistd.h>
#endif

// -----------------------------------------------------------------------------

int DateTime::Get(time_t timestamp)
{
	if (!TIME_SUCCESS(timestamp)) { return DATETIME_INVALID_TIMESTAMP; }

#ifdef DEBUG_BUILD
	const tm* calendarTime = localtime(&timestamp); // Local time
#else
	const tm* calendarTime = gmtime(&timestamp);    // UTC
#endif
	if (!calendarTime) { return DATETIME_CALENDAR_ERROR; }

#if __cplusplus >= 201103L // C++11
	strftime(date, MAX_DATETIME_DATE, "%F", calendarTime);
	strftime(time, MAX_DATETIME_TIME, "%T", calendarTime);
#else
	strftime(date, MAX_DATETIME_DATE, "%Y-%m-%d", calendarTime);
	strftime(time, MAX_DATETIME_TIME, "%H:%M:%S", calendarTime);
#endif
	sprintf(iso8601, "%s (%s)", date, time);
	return DATETIME_SUCCESS;
}

// -----------------------------------------------------------------------------

void Util_Sleep(uint32_t ms)
{
#ifdef OS_WINDOWS
	Sleep((DWORD)ms);
#else
	usleep((useconds_t)(ms * 1000));
#endif
}

size_t ConvertSeconds(char* buffer, size_t bufferSize, uint32_t seconds)
{
	if (!bufferSize) { return 0; }

	const uint32_t timeUnits[] =
	{
		seconds / YEARS_TO_SECONDS(1),                         // Year
		seconds % YEARS_TO_SECONDS(1) / MONTHS_TO_SECONDS(1),  // Month
		seconds % MONTHS_TO_SECONDS(1) / DAYS_TO_SECONDS(1),   // Day
		seconds % DAYS_TO_SECONDS(1) / HOURS_TO_SECONDS(1),    // Hour
		seconds % HOURS_TO_SECONDS(1) / MINUTES_TO_SECONDS(1), // Minute
		seconds % MINUTES_TO_SECONDS(1)                        // Second
	};
	static constexpr const char* suffixes[GetArraySize(timeUnits) * 2] =
	{
	//  Singular   Plural
	//  form       form
		"year",    "years",
		"month",   "months",
		"day",     "days",
		"hour",    "hours",
		"minute",  "minutes",
		"second",  "seconds"
	};

	int i = 0;
	uint32_t a;
	const char* aSuffix;
	while (true)
	{
		a = timeUnits[i];
		aSuffix = suffixes[(i * 2) + (a != 1)]; // e.g.: (a == 1) ? "year" : "years"
		// End of array
		if (i >= (int)(GetArraySize(timeUnits) - 1))
		{
			// Whatever seconds we have
			return snprintf_count(
				snprintf(buffer, bufferSize, "%" PRIu32 " %s", a, aSuffix),
				bufferSize
			);
		}

		// If a == 0 then next index, otherwise index to start looking up from for append
		++i;
		// Skip if current index has no meaningful value
		if (!a) { continue; }

		// Look up value for append, e.g.: 1 year[, 1 second]
		uint32_t b;
		const char* bSuffix;
		do
		{
			b = timeUnits[i];
			bSuffix = suffixes[(i * 2) + (b != 1)];
			++i;
		}
		while (!b && (i < (int)GetArraySize(timeUnits)));

		return snprintf_count(snprintf(
			buffer, bufferSize,
			b ? ("%" PRIu32 " %s, %" PRIu32 " %s") : ("%" PRIu32 " %s"),
			a, aSuffix, b, bSuffix
		), bufferSize);
	}
}
