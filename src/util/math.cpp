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

#include <util/math.hpp>
#include <assert.h>

// -----------------------------------------------------------------------------

/*
	InternalRandomInt32():
		Generate a random 32-bit integer from 0 to INT32_MAX
*/
#if RAND_MAX == INT32_MAX // rand() itself can do the job
#define InternalRandomInt32() ((int32_t)rand())
#else // Generate the number ourselves
static inline int32_t InternalRandomInt32()
{
	// 32 (0) | 31...16 | 16...1 | 1...0
	// All bits but the sign bit are set, ensuring a positive result at all times
	return (((uint32_t)rand() & 0x7FFF) << 16) | (((uint32_t)rand() & 0x7FFF) << 1) | ((uint32_t)rand() & 0x0001);
}
#endif

int32_t RandomInt32(int32_t min, int32_t max)
{
	assert(max >= min);
	assert((min >= ((INT32_MIN + 1) / 2)) && (max <= (INT32_MAX / 2)));
	return min + (InternalRandomInt32() % (max - min + 1));
}

//float RandomFloat(float min, float max)
//{
//	assert(max >= min);
//	// https://stackoverflow.com/a/686373/14197165
//	return min + (InternalRandomInt32() / (INT32_MAX / (max - min)));
//}

// -----------------------------------------------------------------------------
