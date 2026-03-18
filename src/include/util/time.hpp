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

#include <time.h>
#include <stdint.h>
#include <util/common.hpp>
#include <stddef.h>

// Check if call to time() succeeded
#define INVALID_TIMESTAMP ((time_t)-1)
#define TIME_SUCCESS(x) ((x) != INVALID_TIMESTAMP)

// Convert desired time unit to seconds as uint32_t
#define MINUTES_TO_SECONDS(x) ((uint32_t)(x) * 60)       // x * 60s
#define HOURS_TO_SECONDS(x)   ((uint32_t)(x) * 3600)     // x * 60s * 60m
#define DAYS_TO_SECONDS(x)    ((uint32_t)(x) * 86400)    // x * 60s * 60m * 24h
#define MONTHS_TO_SECONDS(x)  ((uint32_t)(x) * 2592000)  // x * 60s * 60m * 24h * 30d
#define YEARS_TO_SECONDS(x)   ((uint32_t)(x) * 31104000) // x * 60s * 60m * 24h * 30d * 12mo

#define SECONDS_BUFFER_SIZE 32 /* Min. buffer size for ConvertSeconds() */

// As if "time_t time(time_t* = nullptr)"
inline auto time() { return time(nullptr); }

// -----------------------------------------------------------------------------

#define DATETIME_SUCCESS           0
#define DATETIME_INVALID_TIMESTAMP 1
#define DATETIME_CALENDAR_ERROR    2

#define MAX_DATETIME_DATE    16 // "YYYY-MM-DD"
#define MAX_DATETIME_TIME    16 // "HH:MM:SS"
#define MAX_DATETIME_ISO8601 32 // "YYYY-MM-DD (HH:MM:SS)"

struct LIBRARY_API DateTime
{
	char date[MAX_DATETIME_DATE];
	char time[MAX_DATETIME_TIME];
	char iso8601[MAX_DATETIME_ISO8601];

	int Get(time_t timestamp = ::time());
};

// -----------------------------------------------------------------------------

LIBRARY_API void   Util_Sleep(uint32_t ms);
LIBRARY_API size_t ConvertSeconds(char* buffer, size_t bufferSize, uint32_t seconds);
