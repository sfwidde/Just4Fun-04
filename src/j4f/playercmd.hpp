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
#include <stdint.h>

#define MAX_PLAYER_CMD_IDENTIFIER  16
#define MAX_PLAYER_CMD_IDENTIFIERS 8
#define MAX_PLAYER_CMD_DATA        3
#define MAX_PLAYER_CMD_PARAM_LIST  32

/* Conditions to meet in order to execute a command */
#define PLAYER_CMD_FLAG_NONE       ((uint32_t)0)
#define PLAYER_CMD_FLAG_SPAWNED    ((uint32_t)1)
#define PLAYER_CMD_FLAG_ALIVE      ((uint32_t)1 << 1)
#define PLAYER_CMD_FLAG_ON_FOOT    ((uint32_t)1 << 2)
#define PLAYER_CMD_FLAG_IN_VEHICLE ((uint32_t)1 << 3)
#define PLAYER_CMD_FLAG_STILL      ((uint32_t)1 << 4)

class PlayerCmdManager;
typedef bool (*PlayerCmdHandler)(Player*, const class PlayerCmdData*);

class PlayerCmd
{
	friend PlayerCmdManager;
	friend bool PlayerCmd_Cmds(Player*, const PlayerCmdData*);

private:
	PlayerCmdHandler m_handler;
	uint32_t         m_flags;
	int              m_identifierCount;
	char             m_identifiers[MAX_PLAYER_CMD_IDENTIFIERS][MAX_PLAYER_CMD_IDENTIFIER];
	char             m_dataMask[MAX_PLAYER_CMD_DATA + 1];
	char             m_paramList[MAX_PLAYER_CMD_PARAM_LIST];

	PlayerCmd();
	~PlayerCmd();
};

// -----------------------------------------------------------------------------

#ifdef DEBUG_BUILD
enum PlayerCmdDataType
{
	PLAYER_CMD_DATA_INT,
	PLAYER_CMD_DATA_FLOAT,
	PLAYER_CMD_DATA_STRING,
	PLAYER_CMD_DATA_PLAYER
};
#endif

class PlayerCmdData
{
	friend PlayerCmdManager;

private:
	union
	{
		int32_t i;
		float   f;
		char*   s;
		Player* p;
	};
#ifdef DEBUG_BUILD
	PlayerCmdDataType m_type;
#endif

public:
	int32_t GetInt() const;
	float   GetFloat() const;
	char*   GetString() const;
	Player* GetPlayer() const;
};

// -----------------------------------------------------------------------------

#define MAX_PLAYER_CMDS 32

extern class PlayerCmdManager
{
	friend bool PlayerCmd_Cmds(Player*, const PlayerCmdData*);

private:
	PlayerCmd* m_cmds[MAX_PLAYER_CMDS];
	int        m_cmdCount;

public:
	PlayerCmdManager();
	~PlayerCmdManager();

	void       Add(PlayerCmdHandler handler, uint32_t flags, const char* dataMask, int identifierCount, ...);
private:
	PlayerCmd* Find(const char* identifier, int* identifierIndex = nullptr) const;
#ifdef DEBUG_BUILD
	PlayerCmd* Find(PlayerCmdHandler handler) const;
#endif
public:
	bool       HandlePlayerTextInput(Player* player, const char* text, char prefix) const;
} *playerCmdManager;
