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

#include "playercmdhandlers.hpp"
#include "../logger.hpp"
#include "../main.hpp"
#include "timercallbacks.hpp"
#include <util/io.hpp>
#include <util/time.hpp>
#include <util/string.hpp>

bool PlayerCmd_Cmds(Player* player, const PlayerCmdData*)
{
	char list[MAX_CHAT_MESSAGE];
	int i = 0;
	int x = 0;
	bool done;
	playerManager->Message(player, CHAT_TYPE_DEBUG, "Commands must be prefixed with either '/' or '!'.");
	while (true)
	{
		done = (i >= playerCmdManager->m_cmdCount);
		// Split list every 10 items so we keep it a little bit organized
		if (!((i + 1) % 10) || done)
		{
			playerManager->Message(player, CHAT_TYPE_INFO, "%s", list);
			if (done) { return true; }
			x = 0;
		}

		// strcat
		x += snprintf_count(snprintf(
			(list + x),
			(MAX_CHAT_MESSAGE - x),
			x ? ", %s" : "%s",
			playerCmdManager->m_cmds[i++]->m_identifiers[0]
		), MAX_CHAT_MESSAGE - x);
	}
}

bool PlayerCmd_Credits(Player* player, const PlayerCmdData*)
{
	time_t currentTimestamp = time();
	const char* fmt;
	char uptime[SECONDS_BUFFER_SIZE];
	if (TIME_SUCCESS(currentTimestamp))
	{
		fmt = ">> [0.4] " SERVER_NAME " by Kelvin\n>> Hosting: Hanney\n>> Uptime: %s";
		ConvertSeconds(uptime, SECONDS_BUFFER_SIZE, (uint32_t)difftime(currentTimestamp, logger->m_sessionBeginTimestamp));
	}
	else { fmt = ">> [0.4] " SERVER_NAME " by Kelvin\n>> Hosting: Hanney"; }

	playerManager->Message(nullptr, CHAT_TYPE_INFO, fmt, uptime);
	playerManager->Message(nullptr, CHAT_TYPE_INFO, "Requested by %s", player->m_name);
	return true;
}

bool PlayerCmd_Me(Player* player, const PlayerCmdData* data)
{
	playerManager->Message(nullptr, CHAT_TYPE_ME, "*** %s %s", player->m_name, data->GetString());
	return true;
}

bool PlayerCmd_Pos(Player* player, const PlayerCmdData*)
{
	// In vehicle
	Vehicle* vehicle = player->GetVehicle();
	const Vector3* pos;
	if (vehicle)
	{
		pos = &vehicle->GetPosition();
		const Vector4& rot = vehicle->GetRotation();
		playerManager->MessageAlt(player, CHAT_TYPE_INFO, "%g, %g, %g", pos->x, pos->y, pos->z);
		playerManager->MessageAlt(player, CHAT_TYPE_INFO, "%g, %g, %g, %g", rot.x, rot.y, rot.z, rot.w);
		return true;
	}

	// On foot
	pos = &player->GetPosition();
	playerManager->MessageAlt(player, CHAT_TYPE_INFO, "%g, %g, %g", pos->x, pos->y, pos->z);
	playerManager->MessageAlt(player, CHAT_TYPE_INFO, "%g", player->GetHeading());
	return true;
}

bool PlayerCmd_Spree(Player* player, const PlayerCmdData*)
{
	char list[MAX_CHAT_MESSAGE];
	int x = 0;
	const Player* plr;
	for (int i = 0; i < MAX_PLAYERS; ++i)
	{
		plr = playerManager->Get(i);
		if (plr && (plr->m_data->m_killingSpree >= 5))
		{
			x += snprintf_count(snprintf(
				(list + x), (MAX_CHAT_MESSAGE - x),
				x ? ", %s (%d)" : "%s (%d)",
				plr->m_name, plr->m_data->m_killingSpree
			), MAX_CHAT_MESSAGE - x);
		}
	}

	playerManager->Message(nullptr, CHAT_TYPE_INFO, x ? "[SPREE] %s" : "There are no players on a killing spree.", list);
	playerManager->Message(nullptr, CHAT_TYPE_INFO, "Requested by %s", player->m_name);
	return true;
}

bool PlayerCmd_Heal(Player* player, const PlayerCmdData*)
{
	if (player->GetHealth() >= 100.0f)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "You don't need to be healed.");
		return false;
	}

	player->ClearCmdProcessTimer(); // Suppress any command process player may be waiting for to finish...
	timerManager->New(&player->m_cmdProcessTimer, TimerCallback_HealPlayer, 5.0f, "i", (int)player->m_id);
	playerManager->Message(player, CHAT_TYPE_DEBUG, "Stand still for 5 seconds or healing process will be unsuccessful.");
	return true;
}

bool PlayerCmd_Fix(Player* player, const PlayerCmdData*)
{
	float vehicleHealth = player->GetVehicle()->GetHealth();
	if (vehicleHealth >= 1000.0f)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "This vehicle does not need to be repaired.");
		return false;
	}
	if (vehicleHealth < 250.0f)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "You cannot repair a vehicle that is on fire.");
		return false;
	}

	player->ClearCmdProcessTimer();
	timerManager->New(&player->m_cmdProcessTimer, TimerCallback_FixPlayerVehicle, 5.0f, "i", (int)player->m_id);
	playerManager->Message(player, CHAT_TYPE_DEBUG, "Stand still for 5 seconds or repair process will be unsuccessful.");
	return true;
}

bool PlayerCmd_Disarm(Player* player, const PlayerCmdData* data)
{
	int n;
	char* token = data->GetString();
	if (!StrCaseCmp(token, "all"))
	{
		n = player->RemoveWeapon();
		if (n < 1)
		{
			playerManager->Message(player, CHAT_TYPE_J4FERROR, "You have no weapons in hand.");
			return false;
		}
	}
	else
	{
		int32_t i;
		n = 0;
		token = strtok(token, " ");
		do
		{
			const WeaponInfo& weaponInfo = StrToInt32(&i, token) ? FindWeapon(i) : FindWeapon(token);
			if ((weaponInfo.id < WEAPON_BRASSKNUCKLE) || (weaponInfo.id > WEAPON_MINIGUN))
			{
				playerManager->Message(player, CHAT_TYPE_J4FERROR, "\"%s\" is an invalid weapon.", token);
				continue;
			}

			if (player->RemoveWeapon(weaponInfo.id) < 1)
			{
				playerManager->Message(player, CHAT_TYPE_J4FERROR, "You have no %s in hand.", weaponInfo.name);
				continue;
			}

			++n;
		}
		while (token = strtok(nullptr, " "));

		if (n < 1) { return false; }
	}

	playerManager->Message(player, CHAT_TYPE_DEBUG, "%d weapon%s been taken away from you.", n, (n != 1) ? "s have" : " has");
	return true;
}

bool PlayerCmd_Eject(Player* player, const PlayerCmdData*)
{
	player->RemoveFromVehicle();
	player->SetPosition(player->GetPosition() + Vector3(0.0f, 0.0f, 10.0f));
	playerManager->Message(nullptr, CHAT_TYPE_INFO, "%s ejected themselves from their vehicle.", player->m_name);
	return true;
}

bool PlayerCmd_Wep(Player* player, const PlayerCmdData* data)
{
	int n = 0;
	char* token = strtok(data->GetString(), " ");
	int32_t weaponId;
	do
	{
		if (!StrToInt32(&weaponId, token)) { weaponId = FindWeapon(token).id; }
		if ((weaponId < WEAPON_BRASSKNUCKLE) || (weaponId > WEAPON_MINIGUN))
		{
			playerManager->Message(player, CHAT_TYPE_J4FERROR, "\"%s\" is an invalid weapon.", token);
			continue;
		}

		player->GiveWeapon(weaponId, 1000);
		++n;
	}
	while (token = strtok(nullptr, " "));

	if (!n) { return false; }
	playerManager->Message(player, CHAT_TYPE_DEBUG, "Weapon%s received.", (n != 1) ? "s" : "");
	return true;
}

bool PlayerCmd_SpawnWep(Player* player, const PlayerCmdData* data)
{
	PlayerData& playerData = *player->m_data;
	char* token = data->GetString();
	if (!StrCaseCmp(token, "clear"))
	{
		if (playerData.m_spawnWeaponCount < 1)
		{
			playerManager->Message(player, CHAT_TYPE_J4FERROR, "You have not set your spawn weapons yet.");
			return false;
		}

		playerData.m_spawnWeaponCount = 0;
		playerManager->Message(player, CHAT_TYPE_DEBUG, "Spawn weapons cleared.");
		return true;
	}

	int32_t i;
	int n = 0;
	bool canGiveWeapons = (player->IsSpawned() && !player->IsDying());
	token = strtok(token, " ");
	do
	{
		const WeaponInfo& weaponInfo = StrToInt32(&i, token) ? FindWeapon(i) : FindWeapon(token);
		if ((weaponInfo.id < WEAPON_BRASSKNUCKLE) || (weaponInfo.id > WEAPON_MINIGUN))
		{
			playerManager->Message(player, CHAT_TYPE_J4FERROR, "\"%s\" is an invalid weapon.", token);
		skip:
			continue;
		}

		// Second or more weapon to add
		if (n)
		{
			// Make sure that no weapons on the list share the same weapon slot, because:
			// - it makes no sense, and
			// - we would overflow m_spawnWeapons either way
			i = 0;
			do
			{
				if (weaponInfo.slotId == playerData.m_spawnWeapons[i++]->slotId)
				{
					goto skip;
				}
			}
			while (i < playerData.m_spawnWeaponCount);
		}
		// First weapon to add
		else
		{
			// Effectively clear old spawn weapons list
			playerData.m_spawnWeaponCount = 0;
			// Disarm the player if we may
			if (canGiveWeapons) { player->RemoveWeapon(); }
		}

		// Add this weapon to the list!
		playerData.m_spawnWeapons[playerData.m_spawnWeaponCount++] = &weaponInfo;
		++n;
		// Give just added weapon to player's hand, if we may
		if (canGiveWeapons) { player->SetWeapon(weaponInfo.id, 1000); }
	}
	while (token = strtok(nullptr, " "));

	if (!n) { return false; }
	playerManager->Message(player, CHAT_TYPE_DEBUG, "Weapon%s added to your spawn weapons list.", (n != 1) ? "s" : "");
	return true;
}
