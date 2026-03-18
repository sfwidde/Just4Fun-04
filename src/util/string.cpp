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

#include <util/string.hpp>
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>

int StrCaseCmp(const char* string1, const char* string2)
{
#if defined(OS_WINDOWS)
	return stricmp(string1, string2);
#elif defined(OS_LINUX)
	return strcasecmp(string1, string2);
#else
	unsigned char c1, c2;
	while (true)
	{
		c1 = tolower((unsigned char)(*string1++));
		c2 = tolower((unsigned char)(*string2++));
		if ((c1 != c2) || !c1) { return c1 - c2; }
	}
#endif
}

char* StrCaseStr(const char* string, const char* substring)
{
#if defined(OS_LINUX) && defined(_GNU_SOURCE)
	return strcasestr((char*)string, substring);
#else
	const char* haystack;
	const char* needle;
	while (true)
	{
		haystack = string;
		needle = substring;
		while (*haystack && (tolower((unsigned char)*needle) == tolower((unsigned char)*haystack)))
		{
			++haystack;
			++needle;
		}
		if (!*needle) { return (char*)string; }
		if (!*string) { return nullptr; }
		++string;
	}
#endif
}

char* StrDup(const char* string)
{
	size_t size = strlen(string) + 1; // +1 to include the null terminator as well
	char* res = new char[size];
	memcpy(res, string, size);
	return res;
}

char* StrTransform(char* string, StrTransformType transformType)
{
	char* p = string;
	if ((transformType == STRTRANSFORM_LOWERCASE) || (transformType == STRTRANSFORM_UPPERCASE))
	{
		int (*fn)(int) = (transformType == STRTRANSFORM_LOWERCASE) ? tolower : toupper;
		while (*p)
		{
			*p = fn((unsigned char)*p);
			++p;
		}
	}
	else if (transformType == STRTRANSFORM_LEFTSTRIP)
	{
		if (isspace((unsigned char)*p))
		{
			while (isspace((unsigned char)(*++p)));
			memmove(string, p, (strlen(p) + 1));
		}
	}
	else if (transformType == STRTRANSFORM_RIGHTSTRIP)
	{
		p += strlen(string);
		while ((p > string) && isspace((unsigned char)(*--p))) { *p = '\0'; }
	}
	else if (transformType == STRTRANSFORM_STRIP)
	{
		StrTransform(StrTransform(string, STRTRANSFORM_LEFTSTRIP), STRTRANSFORM_RIGHTSTRIP);
	}
	return string;
}

bool StrToInt32(int32_t* result, const char* string)
{
	char* p;
	long x = strtol(string, &p, 10);
	if (*p || !*string) { return false; }

	if (result)
	{
	// Ensure consistency across all platforms
	#if LONG_MAX > INT32_MAX
		if      (x < INT32_MIN) { x = INT32_MIN; }
		else if (x > INT32_MAX) { x = INT32_MAX; }
	#endif
		*result = (int32_t)x;
	}
	return true;
}

bool StrToFloat(float* result, const char* string)
{
	char* p;
	float x = strtof(string, &p);
	if (*p || !*string) { return false; }

	if (result) { *result = x; }
	return true;
}

const char* StrAOrAn(const char* word, bool capitalize)
{
	// This isn't necessarily how the indefinite article rule
	// is applied in English but it should work for most cases
	// hopefully
	switch (tolower((unsigned char)*word))
	{
	case 'a':
	case 'e':
	case 'i':
	case 'o':
	case 'u':
		return (capitalize ? "An" : "an");

	default:
		return (capitalize ? "A" : "a");

	case '\0':
		return "";
	}
}
