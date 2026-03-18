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

#include <math.h>
#include <util/common.hpp>
#include <stdint.h>
#include <stdlib.h>

// -----------------------------------------------------------------------------

enum ColorType
{
	COLOR_RGB,
	COLOR_RGBA,
	COLOR_ARGB
};

class LIBRARY_API Color
{
public:
	uint8_t r, g, b, a;

	constexpr Color() : Color(0, 0, 0) {}
	constexpr Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
	constexpr Color(uint32_t color, ColorType format = COLOR_RGBA);

	constexpr uint32_t GetAsUInt(ColorType format = COLOR_RGBA) const;
	float GetDistance(Color other) const;
};

constexpr Color::Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	this->r = r;
	this->g = g;
	this->b = b;
	this->a = a;
}

constexpr Color::Color(uint32_t color, ColorType format)
{
	// https://stackoverflow.com/a/2342149/14197165
	switch (format)
	{
	case COLOR_RGBA:
		r = ((color & 0xFF000000) >> 24);
		g = ((color & 0x00FF0000) >> 16);
		b = ((color & 0x0000FF00) >> 8);
		a = ((color & 0x000000FF));
		return;

	default:
	case COLOR_ARGB:
	case COLOR_RGB:
		a = ((color & 0xFF000000) >> 24);
		r = ((color & 0x00FF0000) >> 16);
		g = ((color & 0x0000FF00) >> 8);
		b = ((color & 0x000000FF));
		return;
	}
}

constexpr uint32_t Color::GetAsUInt(ColorType format) const
{
	switch (format)
	{
	case COLOR_RGBA: return ((uint32_t)r << 24) | ((uint32_t)g << 16) | ((uint32_t)b << 8) | (a);
	case COLOR_ARGB: return ((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | (b);
	default:
	case COLOR_RGB:  return ((uint32_t)r << 16) | ((uint32_t)g << 8) | (b);
	}
}

inline float Color::GetDistance(Color other) const
{
	// https://en.wikipedia.org/wiki/Color_difference#sRGB
	return sqrtf(
		powf((float)other.r - r, 2.0f) +
		powf((float)other.g - g, 2.0f) +
		powf((float)other.b - b, 2.0f)
	);
}

// -----------------------------------------------------------------------------

class LIBRARY_API Vector3
{
public:
	float x, y, z;

	constexpr Vector3() { Invalidate(); }
	constexpr Vector3(float x, float y, float z);

	constexpr void Invalidate() { x = y = z = NAN; }
	constexpr bool IsValid() const { return (x == x) && (y == y) && (z == z); } // !NAN

	constexpr Vector3 operator+(const Vector3& other) const;
	float GetDistance(const Vector3& other) const;
};

constexpr Vector3::Vector3(float x, float y, float z)
{
	this->x = x;
	this->y = y;
	this->z = z;
}

constexpr Vector3 Vector3::operator+(const Vector3& other) const
{
	return Vector3((x + other.x), (y + other.y), (z + other.z));
}

inline float Vector3::GetDistance(const Vector3& other) const
{
	// https://bitbucket.org/stormeus/0.4-squirrel/src/3303346a7f41f99bb33e7bd3d840a7155d8bcf86/UtilStructs.cpp#lines-22
	return sqrtf(
		powf((x - other.x), 2.0f) +
		powf((y - other.y), 2.0f) +
		powf((z - other.z), 2.0f)
	);
}

class LIBRARY_API Vector4 : public Vector3
{
public:
	float w;

	constexpr Vector4() { w = NAN; }
	constexpr Vector4(float x, float y, float z, float w) : Vector3(x, y, z) { this->w = w; }

	constexpr void Invalidate() = delete;
	constexpr bool IsValid() const = delete;
	constexpr Vector3 operator+(const Vector3&) const = delete;
	float GetDistance(const Vector3&) const = delete;
};

// -----------------------------------------------------------------------------

LIBRARY_API int32_t RandomInt32(int32_t min, int32_t max);
//LIBRARY_API float RandomFloat(float min, float max);

// -----------------------------------------------------------------------------
