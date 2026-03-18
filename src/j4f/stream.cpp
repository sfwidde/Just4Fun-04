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

#include "stream.hpp"
#include "logger.hpp"
#include <util/string.hpp>

Stream::~Stream()
{
	LOG_DEBUG("Stream::~Stream()");
}

bool Stream::Write(const void* data, size_t dataSize)
{
	if (!CanReadOrWrite(dataSize)) { return false; }

	memcpy((m_data + m_dataSize), data, dataSize);
	m_dataSize += dataSize;
	return true;
}

bool Stream::Read(void* result, size_t resultSize)
{
	if (!CanReadOrWrite(resultSize)) { return false; }

	memcpy(result, (m_data + m_dataSize), resultSize);
	m_dataSize += resultSize;
	return true;
}

// -----------------------------------------------------------------------------

Stream::Stream()
{
	LOG_DEBUG("Stream::Stream()");

	m_dataSize = 0;
	m_maxDataSize = MAX_STREAM_SIZE;
}

bool Stream::WriteString(const char* x)
{
	// We cannot write a string if we cannot write its length first
	uint16_t lengthBE;
	if (!CanReadOrWrite(sizeof(lengthBE))) { return false; }

	size_t length = strlen(x);
	// Does string need to be truncated?
	if (!CanReadOrWrite(sizeof(lengthBE) + length))
	{
		// Length now covers whatever room we have left for this stream
		length = (m_maxDataSize - sizeof(lengthBE) - m_dataSize);
	}

	// Little-endian to big-endian:
	// https://bitbucket.org/stormeus/0.4-squirrel/src/3303346a7f41f99bb33e7bd3d840a7155d8bcf86/CStream.cpp#lines-70
	lengthBE = (((uint16_t)length >> 8) & 0xFF) | (((uint16_t)length & 0xFF) << 8);
	Write(&lengthBE, sizeof(lengthBE));
	Write(x, length);
	return true;
}

// -----------------------------------------------------------------------------

Stream::Stream(const void* data, size_t dataSize)
{
	LOG_DEBUG("Stream::Stream(%p, %zu)", data, dataSize);

	m_maxDataSize = (dataSize > MAX_STREAM_SIZE) ? MAX_STREAM_SIZE : dataSize;
	memcpy(m_data, data, m_maxDataSize);
	m_dataSize = 0;
}

bool Stream::ReadString(char* buffer, size_t bufferSize, size_t* length)
{
	// We cannot read a string if:
	// - the buffer we are storing it in is just too small to even be able to hold
	// a single character, or
	// - we cannot retrieve its length first to properly null-terminate it later
	uint16_t len;
	if (!bufferSize || !Read(&len, sizeof(len))) { return false; }

	// Big-endian to little-endian:
	// https://bitbucket.org/stormeus/0.4-squirrel/src/3303346a7f41f99bb33e7bd3d840a7155d8bcf86/CStream.cpp#lines-170
	len = ((len >> 8) & 0xFF) | ((len & 0xFF) << 8);
	// Does string need to be truncated?
	if (!CanReadOrWrite(len))
	{
		// Length now covers whatever room we have left for this stream
		len = (uint16_t)(m_maxDataSize - m_dataSize);
	}

	// Maximum characters we can write to buffer (excluding the null terminator)
	size_t maxLen = (bufferSize - 1);
	// Stream's string is larger than what buffer can hold
	if (len > maxLen)
	{
		// Read characters up to what buffer can hold
		Read(buffer, maxLen);
		buffer[maxLen] = '\0';
		// Ignore remaining characters that could not be stored into buffer
		// but are still present in stream's data so that subsequent calls to
		// Read* methods don't end up returning incorrect results
		m_dataSize += (len - maxLen);
		if (length) { *length = maxLen; }
		return true;
	}

	// Fully store string into buffer
	Read(buffer, len);
	buffer[len] = '\0';
	if (length) { *length = len; }
	return true;
}
