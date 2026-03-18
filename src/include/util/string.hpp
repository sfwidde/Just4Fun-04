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

#include <string.h>
#include <util/common.hpp>
#include <stdint.h>

enum StrTransformType
{
	STRTRANSFORM_LOWERCASE,
	STRTRANSFORM_UPPERCASE,
	STRTRANSFORM_LEFTSTRIP,
	STRTRANSFORM_RIGHTSTRIP,
	STRTRANSFORM_STRIP
};

LIBRARY_API int         StrCaseCmp(const char* string1, const char* string2);
LIBRARY_API char*       StrCaseStr(const char* string, const char* substring);
LIBRARY_API char*       StrDup(const char* string); // Do NOT use free()! MUST use delete[] instead!!
LIBRARY_API char*       StrTransform(char* string, StrTransformType transformType);
LIBRARY_API bool        StrToInt32(int32_t* result, const char* string);
LIBRARY_API bool        StrToFloat(float* result, const char* string);
LIBRARY_API const char* StrAOrAn(const char* word, bool capitalize = false);
