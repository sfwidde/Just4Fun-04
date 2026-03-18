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

#include "logger.hpp"
#include <stdlib.h>

#define ABORT(format, ...) \
	do { \
		LOG_ERROR((format), ##__VA_ARGS__); \
		abort(); \
	} while (false)

#ifdef DEBUG_BUILD
#define ASSERT(condition, format, ...) \
	do { \
		if (!(condition)) { \
			ABORT((format), ##__VA_ARGS__); \
		} \
	} while (false)
#else
#define ASSERT(condition, format, ...) ((void)0)
#endif
