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

#include "playercmd.hpp"
#include "logger.hpp"
#include "assert.hpp"
#include <stdarg.h>
#include <util/string.hpp>
#include <util/io.hpp>
#include <ctype.h>
#include <util/common.hpp>

PlayerCmd::PlayerCmd()
{
	LOG_DEBUG("PlayerCmd::PlayerCmd()");
}

PlayerCmd::~PlayerCmd()
{
	LOG_DEBUG("PlayerCmd::~PlayerCmd()");
}

// -----------------------------------------------------------------------------

int32_t PlayerCmdData::GetInt() const
{
	ASSERT((m_type == PLAYER_CMD_DATA_INT), "Player command data type mismatch (PLAYER_CMD_DATA_INT).");
	return i;
}

float PlayerCmdData::GetFloat() const
{
	ASSERT((m_type == PLAYER_CMD_DATA_FLOAT), "Player command data type mismatch (PLAYER_CMD_DATA_FLOAT).");
	return f;
}

char* PlayerCmdData::GetString() const
{
	ASSERT((m_type == PLAYER_CMD_DATA_STRING), "Player command data type mismatch (PLAYER_CMD_DATA_STRING).");
	return s;
}

Player* PlayerCmdData::GetPlayer() const
{
	ASSERT((m_type == PLAYER_CMD_DATA_PLAYER), "Player command data type mismatch (PLAYER_CMD_DATA_PLAYER).");
	return p;
}

// -----------------------------------------------------------------------------

PlayerCmdManager::PlayerCmdManager()
{
	LOG_DEBUG("PlayerCmdManager::PlayerCmdManager()");

	m_cmdCount = 0;
}

PlayerCmdManager::~PlayerCmdManager()
{
	LOG_DEBUG("PlayerCmdManager::~PlayerCmdManager()");

	for (int i = 0; i < m_cmdCount; ++i) { delete m_cmds[i]; }
}

void PlayerCmdManager::Add(PlayerCmdHandler handler, uint32_t flags, const char* dataMask, int identifierCount, ...)
{
	// Make sure we can push a new command with the provided arguments
#ifdef DEBUG_BUILD
	const PlayerCmd* existingCmd = Find(handler);
	ASSERT(!existingCmd, "Player command handler %p is already in use by command \"%s\".",
		(void*)handler, existingCmd->m_identifiers[0]);
#endif
	ASSERT((identifierCount > 0) && (identifierCount <= MAX_PLAYER_CMD_IDENTIFIERS), "Too few (< 1) or too many (> %d) "
		"player command identifiers (%d).", MAX_PLAYER_CMD_IDENTIFIERS, identifierCount);
	ASSERT((m_cmdCount < MAX_PLAYER_CMDS), "Player command manager cannot hold any more commands.");

	// Create a new command
	PlayerCmd* newCmd = new PlayerCmd;
	newCmd->m_handler = handler;
	newCmd->m_flags = flags;
	newCmd->m_identifierCount = 0;

	// Grab identifiers from the stack
	va_list ap;
	const char* x;
	int n, i;
	va_start(ap, identifierCount);
	do
	{
		x = va_arg(ap, char*);

	#ifdef DEBUG_BUILD
		// Validate length
		n = (int)strlen(x);
		ASSERT((n <= (MAX_PLAYER_CMD_IDENTIFIER - 1)), "Player command identifier \"%s\" "
			"is too long (%d/%d).", x, n, (MAX_PLAYER_CMD_IDENTIFIER - 1));

		// Make sure command doesn't already exist
		existingCmd = Find(x);
		ASSERT(!existingCmd, "Player command \"%s\" already exists.", x);

		// Make sure we have no identifier duplicates so far
		for (i = 0; i < newCmd->m_identifierCount; ++i)
		{
			ASSERT(StrCaseCmp(x, newCmd->m_identifiers[i]),
				"Player command identifier \"%s\" repeats itself.", x);
		}
	#endif

		// Append identifier to newCmd
		strcpy(newCmd->m_identifiers[newCmd->m_identifierCount++], x);
	}
	while (newCmd->m_identifierCount < identifierCount);
	va_end(ap);

	// Parse dataMask if we should
	n = 0;
	if (dataMask && *dataMask)
	{
		i = 0;
		do
		{
			// Find delimiter '|' or '\0' so we know where token ends
			x = strchr(dataMask, '|');
			if (!x) { x = strchr(dataMask, '\0'); }

			// Token's first character always denotes the data type
			ASSERT((*dataMask == 'i') || (*dataMask == 'f') || (*dataMask == 's') || (*dataMask == 'p'),
				"Invalid player command data type '%c'.", *dataMask);
			ASSERT((n < MAX_PLAYER_CMD_DATA), "Player command cannot hold any more data.");
			newCmd->m_dataMask[n++] = *dataMask;

		#ifdef DEBUG_BUILD
			++dataMask;
			ASSERT((*dataMask == ':'), "Invalid player command data format.");
			++dataMask;
		#else
			dataMask += 2;
		#endif
			// Anything after ':' is treated as part of the parameter list
			i += snprintf_count(snprintf(
				(newCmd->m_paramList + i),
				(MAX_PLAYER_CMD_PARAM_LIST - i),
				(i ? " <%.*s>" : "<%.*s>"),
				(int)(x - dataMask), dataMask
			), MAX_PLAYER_CMD_PARAM_LIST - i);

			// Next token
			dataMask = (x + 1);
		}
		while (*x);
	}

	newCmd->m_dataMask[n] = '\0';
	m_cmds[m_cmdCount++] = newCmd;
}

PlayerCmd* PlayerCmdManager::Find(const char* identifier, int* identifierIndex) const
{
	PlayerCmd* cmd;
	for (int i = 0, j; i < m_cmdCount; ++i)
	{
		cmd = m_cmds[i];
		for (j = 0; j < cmd->m_identifierCount; ++j)
		{
			if (!StrCaseCmp(identifier, cmd->m_identifiers[j]))
			{
				if (identifierIndex) { *identifierIndex = j; }
				return cmd;
			}
		}
	}
	return nullptr;
}

#ifdef DEBUG_BUILD
PlayerCmd* PlayerCmdManager::Find(PlayerCmdHandler handler) const
{
	PlayerCmd* cmd;
	for (int i = 0; i < m_cmdCount; ++i)
	{
		cmd = m_cmds[i];
		if (handler == cmd->m_handler)
		{
			return cmd;
		}
	}
	return nullptr;
}
#endif

static char* GetNextRawCmdArgument(char* string)
{
	while (true)
	{
		if (!*string) { return nullptr; }
		if (!isspace((unsigned char)(*string++))) { continue; }

		string[-1] = '\0';
		StrTransform(string, STRTRANSFORM_LEFTSTRIP);
		return *string ? string : nullptr;
	}
}

bool PlayerCmdManager::HandlePlayerTextInput(Player* player, const char* text, char prefix) const
{
	// Make a copy of 'text' so that we can parse it
	char cmdText[MAX_CHAT_MESSAGE / 2];
	snprintf(cmdText, sizeof(cmdText), "%s", text);

	// Get full, raw arguments list (if any) and
	// null-terminate 'cmdText' while we're at it
	char* arg = GetNextRawCmdArgument(cmdText);

	// Find out if the desired command actually exists
	int i;
	const PlayerCmd* cmd = Find(cmdText, &i);
	if (!cmd)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "Invalid command. Type /cmds to display a list of commands.");
		return false;
	}

	// Does player meet required conditions at this very moment to execute this command?
	if (HAS_ANY_FLAGS(cmd->m_flags, PLAYER_CMD_FLAG_SPAWNED) && !player->IsSpawned())
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "You must be spawned to use this command.");
		return false;
	}
	if (HAS_ANY_FLAGS(cmd->m_flags, PLAYER_CMD_FLAG_ALIVE) && player->IsDying())
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "You cannot use this command while dying.");
		return false;
	}
	const Vehicle* vehicle = player->GetVehicle();
	if (HAS_ANY_FLAGS(cmd->m_flags, PLAYER_CMD_FLAG_ON_FOOT) && vehicle)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "You must be on foot to use this command.");
		return false;
	}
	if (HAS_ANY_FLAGS(cmd->m_flags, PLAYER_CMD_FLAG_IN_VEHICLE) && !vehicle)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "You must be in a vehicle to use this command.");
		return false;
	}
	if (HAS_ANY_FLAGS(cmd->m_flags, PLAYER_CMD_FLAG_STILL) && player->m_isMoving)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "You must be standing still to use this command.");
		return false;
	}

	// Command does not expect any arguments so we call its handler right away
	const char* p = cmd->m_dataMask;
	if (!*p) { return cmd->m_handler(player, nullptr); }

	// Parse input arguments
	PlayerCmdData data[MAX_PLAYER_CMD_DATA];
	int dataCount = 0;
	char* next;
	while (true)
	{
		// Incomplete arguments
		if (!arg)
		{
			playerManager->Message(player, CHAT_TYPE_DEBUG, "Command syntax: %c%s %s", prefix, cmd->m_identifiers[i], cmd->m_paramList);
			return false;
		}

		// Avoid splitting the last argument so that it can be fully interpreted as-is
		// if needed by the callee (mostly for text: messages, reasons, etc.)
		if (p[1]) { next = GetNextRawCmdArgument(arg); }

		switch (*p)
		{
		case 'i': // 'i'nteger
			if (!StrToInt32(&data[dataCount].i, arg))
			{
				playerManager->Message(player, CHAT_TYPE_J4FERROR, "Command argument #%d expected a number.", dataCount + 1);
				return false;
			}

		#ifdef DEBUG_BUILD
			data[dataCount].m_type = PLAYER_CMD_DATA_INT;
		#endif
			++dataCount;
			break;

		case 'f': // 'f'loat
			if (!StrToFloat(&data[dataCount].f, arg))
			{
				playerManager->Message(player, CHAT_TYPE_J4FERROR, "Command argument #%d expected a decimal number.", dataCount + 1);
				return false;
			}

		#ifdef DEBUG_BUILD
			data[dataCount].m_type = PLAYER_CMD_DATA_FLOAT;
		#endif
			++dataCount;
			break;

		case 's': // 's'tring
			data[dataCount].s = arg;
		#ifdef DEBUG_BUILD
			data[dataCount].m_type = PLAYER_CMD_DATA_STRING;
		#endif
			++dataCount;
			break;

		case 'p': // 'p'layer
			data[dataCount].p = playerManager->FindPlayer(arg);
			if (!data[dataCount].p)
			{
				playerManager->Message(player, CHAT_TYPE_J4FERROR, "Command argument #%d expected an online player.", dataCount + 1);
				return false;
			}

		#ifdef DEBUG_BUILD
			data[dataCount].m_type = PLAYER_CMD_DATA_PLAYER;
		#endif
			++dataCount;
			break;
		}

		// This is the last argument and we are therefore done here
		if (!p[1]) { return cmd->m_handler(player, data); }

		// Next argument
		arg = next;
		++p;
	}
}
