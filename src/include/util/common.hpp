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

#include <stddef.h>

#ifdef OS_WINDOWS
	#define LIBRARY_EXPORT __declspec(dllexport)
	#define LIBRARY_IMPORT __declspec(dllimport)
#else // OS_LINUX
	#define LIBRARY_EXPORT __attribute__((visibility("default")))
	#define LIBRARY_IMPORT
#endif

#ifdef LIBRARY_IMPORTS // 'j4f' imports
	#define LIBRARY_API LIBRARY_IMPORT
#else // Whatever else exports
	#define LIBRARY_API LIBRARY_EXPORT
#endif

#define BEGIN_C_LINKAGE extern "C" {
#define END_C_LINKAGE   }

// Add, clear and check for flags in a specific variable
#define ADD_FLAGS(x, flags)     ((x) | (flags))
#define CLEAR_FLAGS(x, flags)   ((x) & ~(flags))
#define HAS_ANY_FLAGS(x, flags) (!!((x) & (flags)))
#define HAS_ALL_FLAGS(x, flags) (((x) & (flags)) == (flags))

typedef unsigned char BYTE;

// https://stackoverflow.com/a/18078435/14197165
template<typename T, size_t N>
constexpr size_t GetArraySize(const T (&)[N]) { return N; }

/*
	Attempt to find a matching zero (or NULL pointer) in an array. The array
	must be fully initialized, otherwise the behavior is undefined. If successful,
	index at which the match took place is returned, otherwise -1 is returned
*/
template<typename T>
ptrdiff_t FindZeroInArray(const T* array, size_t elementCount)
{
	for (size_t i = 0; i < elementCount; ++i)
	{
		if (!array[i])
		{
			return (ptrdiff_t)i;
		}
	}
	return (ptrdiff_t)-1;
}
