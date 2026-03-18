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

#include "entity/player.hpp"
#include <stddef.h>
#include <util/common.hpp>

#define MAX_STREAM_SIZE 256 /* Increase as needed. Goes up to 4096 bytes MAX. */

/* Stream identifiers */
#define STREAM_ID_DEATH_COORDS     (-0x131C9B1) // :D
#define STREAM_ID_EVENTBOX_MESSAGE (-0x1348BE5)
#define STREAM_ID_ON_MOVE          (-0x1352584)
//#define STREAM_ID_CHECKPOINT_ENTER (-0x13525D4)

class Stream
{
	friend void PlayerManager::SendStream(const Player*, const Stream&) const;

private:
	size_t m_dataSize;
	size_t m_maxDataSize;
	BYTE   m_data[MAX_STREAM_SIZE];

public:
	~Stream();

private:
	bool CanReadOrWrite(size_t size) const { return (m_dataSize + size) <= m_maxDataSize; }
	bool Write(const void* data, size_t dataSize);
	bool Read(void* result, size_t resultSize);

public:
	/* Write methods */
	Stream();
	bool WriteByte(uint8_t x) { return Write(&x, sizeof(x)); }
	bool WriteInt(int32_t x)  { return Write(&x, sizeof(x)); }
	bool WriteFloat(float x)  { return Write(&x, sizeof(x)); }
	bool WriteString(const char* x);

	/* Read methods */
	Stream(const void* data, size_t dataSize);
	bool ReadByte(uint8_t& x) { return Read(&x, sizeof(x)); }
	bool ReadInt(int32_t& x)  { return Read(&x, sizeof(x)); }
	bool ReadFloat(float& x)  { return Read(&x, sizeof(x)); }
	bool ReadString(char* buffer, size_t bufferSize, size_t* length = nullptr);
};
