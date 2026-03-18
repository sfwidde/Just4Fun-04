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

#include "main.hpp"
#include "logger.hpp"
#include "timer.hpp"
#include "entity/pickup.hpp"
#include "entity/vehicle.hpp"
#include "playercmd.hpp"
#include "entity/player.hpp"
#include "loader.hpp"
#include "stream.hpp"
#include <util/io.hpp>
#include <util/time.hpp>
#include <stdlib.h>
#include <inttypes.h>
#include <util/string.hpp>

#define CALLBACK_NORETVAL  return
#define CALLBACK_HASRETVAL return 0
#define GET_ENTITY(entityType, entityVar, entityId, returnStatus) \
	do { \
		(entityVar) = entityType##Manager->Get(entityId); \
		if (!(entityVar)) { \
			LOG_ERROR("Unable to retrieve " #entityType " at index %" PRId32 ".", (entityId)); \
			returnStatus; /* Abort function's execution */ \
		} \
	} while (false)
#define GET_PLAYER(playerVar, playerId, returnStatus)    GET_ENTITY(player, playerVar, playerId, returnStatus)
#define GET_VEHICLE(vehicleVar, vehicleId, returnStatus) GET_ENTITY(vehicle, vehicleVar, (vehicleId) - 1, returnStatus)
#define GET_PICKUP(pickupVar, pickupId, returnStatus)    GET_ENTITY(pickup, pickupVar, pickupId, returnStatus)

PluginFuncs*      vcmpFunctions;
Logger*           logger;
TimerManager*     timerManager;
PickupManager*    pickupManager;
VehicleManager*   vehicleManager;
PlayerCmdManager* playerCmdManager;
PlayerManager*    playerManager;

static void OnServerShutdown(void);

// -----------------------------------------------------------------------------

static void PrintTimed(const char* message)
{
	while (*message)
	{
		putchar(*message++);
		fflush(stdout); // Immediate effect
		Util_Sleep(14);
	}
	putchar('\n');
}

// -----------------------------------------------------------------------------

static uint8_t OnServerInitialise(void)
{
	logger           = new Logger;
	timerManager     = new TimerManager;
	pickupManager    = new PickupManager;
	vehicleManager   = new VehicleManager;
	playerCmdManager = new PlayerCmdManager;
	playerManager    = new PlayerManager;
	LOG_INFO("Initializing " SERVER_NAME "...");
	PrintTimed("_______________________________________________");

	void (*loaderFuncs[])() =
	{
		ApplyServerSettings,
		AddPlayerClasses,
		RegisterPlayerKeyBinds,
		ApplyWeaponDataValues,
		LoadServerVehicles,
		LoadServerCheckpoints,
		AddPlayerCommands,
		LoadServerTimers,
		nullptr
	};
	for (auto func = loaderFuncs; *func; ++func)
	{
		(*func)();
		Util_Sleep(50);
	}

	PrintTimed("________________________________________________");
	LOG_INFO(SERVER_NAME " has initialized.");
	putchar('\n');
	atexit(OnServerShutdown);
	return 1;
}

static void OnServerShutdown(void)
{
	putchar('\n');
	LOG_INFO("Shutting down " SERVER_NAME "...");
	PrintTimed("________________________________________________");

	// ...

	//PrintTimed("______________________________________________");
	LOG_INFO(SERVER_NAME " has shut down.");
	delete playerManager;
	delete playerCmdManager;
	delete vehicleManager;
	delete pickupManager;
	delete timerManager;
	delete logger;
}

static void OnServerFrame(float elapsedTime)
{
	timerManager->Process(elapsedTime);
}

// -----------------------------------------------------------------------------

static void OnPlayerConnect(int32_t playerId)
{
	// Attempt to allocate a new player
	Player* player;
	int x = playerManager->New(&player, playerId);
	if (x != ENTITY_SUCCESS)
	{
		LOG_ERROR("Unable to allocate a new player at index %" PRId32 " (%d).", playerId, x);
		return;
	}
	LOG_INFO("%s connected (ID: %" PRId32 " | IPv4: %s | UIDv1: %s | UIDv2: %s).",
		player->m_name, player->m_id, player->m_ipv4, player->m_uidv1, player->m_uidv2);

	if (!player->IsNameValid())
	{
		playerManager->Message(nullptr, CHAT_TYPE_INFO, "Kicking out %s due to an invalid nickname used.", player->m_name);
		player->Kick();
		return;
	}

	playerManager->Message(player, CHAT_TYPE_J4FINFO, "Welcome to " SERVER_NAME ", %s!", player->m_name);
	playerManager->Message(player, CHAT_TYPE_J4FINFO, "Type /cmds to view a list of commands.");

#ifndef DEBUG_BUILD
	// Fuck u Alpays  - Kelvin
	static time_t msfg;
	time_t currentTimestamp = time();
	if (StrCaseStr(player->m_name, "Kelvin") &&
		(difftime(currentTimestamp, msfg) > HOURS_TO_SECONDS(1)))
	{
		playerManager->Announce(nullptr, 3, "Money Success Fame Glamour!");
		playerManager->PlaySound(nullptr, 50000);
		msfg = currentTimestamp;
	}
#endif
}

static void OnPlayerDisconnect(int32_t playerId, vcmpDisconnectReason reason)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
	LOG_INFO("%s disconnected (%s).", player->m_name, vcmpDisconnectReasonToString(reason));

	player->EndKillingSpree();

	// Delete previously allocated player
	playerManager->Delete(player);
}

static void OnClientScriptData(int32_t playerId, const uint8_t* data, size_t size)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
	LOG_DEBUG("Received %zu %s of data by %s's client.", size, (size != 1) ? "bytes" : "byte", player->m_name);

	// Load up received data
	Stream stream(data, size);
	// Identify reason for send
	int32_t streamId = 0;
	stream.ReadInt(streamId);
	switch (streamId)
	{
	case STREAM_ID_DEATH_COORDS:
		player->HandleDeathCoords(stream);
		return;

	case STREAM_ID_ON_MOVE:
		player->HandleOnMove(stream);
		return;

	default:
		LOG_ERROR("%s's client provided an unrecognizable stream identifier (%" PRId32 ").", player->m_name, streamId);
		return;
	}
}

static uint8_t OnPlayerRequestClass(int32_t playerId, int32_t offset)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_HASRETVAL);

	player->SetHeading(0.0f);
	playerManager->Announce(player, 5, (player->GetTeam() == TEAM_FREE) ? "~h~Free Team" : "");
	return 1;
}

static uint8_t OnPlayerRequestSpawn(int32_t playerId)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_HASRETVAL);
	LOG_INFO("%s is attempting to spawn...", player->m_name);

	// Spawn sound like on 0.3z R2
	playerManager->PlaySound(player, 367);
	playerManager->PlaySound(player, 368);
	playerManager->PlaySound(player, 369);
	return 1;
}

static void OnPlayerSpawn(int32_t playerId)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
	LOG_INFO("%s spawned.", player->m_name);

	playerManager->Announce(player, 5, "");
	playerManager->Event(nullptr, CHAT_TYPE_CHAT, "%s spawned.", player->m_name);

	const PlayerData& playerData = *player->m_data;
	/* DiePos */
	if ((playerData.m_lastDeathPosEnabled) && (playerData.m_lastDeathPos.IsValid()))
	{
		player->SetPosition(playerData.m_lastDeathPos);
	}
	/* SpawnWep */
	if (playerData.m_spawnWeaponCount > 0)
	{
		player->RemoveWeapon();
		int i = 0;
		do
		{
			player->SetWeapon(playerData.m_spawnWeapons[i++]->id, 1000);
		}
		while (i < playerData.m_spawnWeaponCount);
	}

	player->EnableSpawnProtection();
}

static void OnPlayerDeath(int32_t playerId, int32_t killerId, int32_t reason, vcmpBodyPart bodyPart)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
	Player* killer = playerManager->Get(killerId);
	const char* weaponName = FindWeapon(reason).name;
	const char* bodyPartName = vcmpBodyPartToString(bodyPart);

	playerManager->Announce(player, 5, "Wasted!");
	player->EndKillingSpree(killer);

	// Self-kill
	if (!killer)
	{
		LOG_INFO("%s died (%s) (%s).", player->m_name, weaponName, bodyPartName);
		return;
	}

	// Responsible death
	LOG_INFO("%s killed %s (%s) (%s).", killer->m_name, player->m_name, weaponName, bodyPartName);

	float hpAddon = 10.0f;
	int32_t cashAddon = 500;
	if (killer->IncKillingSpree())
	{
		int spree = killer->m_data->m_killingSpree;
		hpAddon *= (spree / 2.5f);
		cashAddon += ((int32_t)spree * 100);
	}
	if (!killer->IsDying()) { killer->AddHealth(hpAddon); }
	// Cosmetic only -- money ain't got no use for this game mode!
	killer->AddCash(cashAddon);
	player->AddCash(-250);
}

static uint8_t OnPlayerRequestEnterVehicle(int32_t playerId, int32_t vehicleId, int32_t slotIndex)
{
	Player* player;
	Vehicle* vehicle;
	GET_PLAYER(player, playerId, CALLBACK_HASRETVAL);
	GET_VEHICLE(vehicle, vehicleId, CALLBACK_HASRETVAL);

	// (Shouldn't this be done by the VC:MP client itself? (waste my time))
	//
	// Is there a weapon we can switch to?
	if (player->GetWeaponAtSlot(WEAPON_SLOT_SUBMACHINE) != WEAPON_FIST)
	{
		// Behavior from SP (and by extension R2) that facilitates drive-bying
		// by automatically switching to an SMG
		player->m_lastWeaponSlotId = player->GetWeaponSlot();
		player->SetWeaponSlot(WEAPON_SLOT_SUBMACHINE);
	}
	// Nope - make sure no action is performed upon exit
	else { player->m_lastWeaponSlotId = -1; }

	return 1;
}

static void OnPlayerEnterVehicle(int32_t playerId, int32_t vehicleId, int32_t slotIndex)
{
	Player* player;
	Vehicle* vehicle;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
	GET_VEHICLE(vehicle, vehicleId, CALLBACK_NORETVAL);

	const char* vehicleName = FindVehicle(vehicle->GetModel()).name;
	playerManager->Message(player, CHAT_TYPE_DEBUG, "You have entered %s %s (ID: %" PRId32 ").",
		StrAOrAn(vehicleName), vehicleName, vehicle->m_vcmpPoolId);
}

static void OnPlayerExitVehicle(int32_t playerId, int32_t vehicleId)
{
	Player* player;
	Vehicle* vehicle;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
	GET_VEHICLE(vehicle, vehicleId, CALLBACK_NORETVAL);

	if (player->m_lastWeaponSlotId != -1)
	{
		player->SetWeaponSlot(player->m_lastWeaponSlotId);
	}
}

static void OnPlayerActionChange(int32_t playerId, int32_t oldAction, int32_t newAction)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);

	switch (newAction)
	{
	case 16:
	case 17:
		// Disable spawn protection as soon as player is ready to fight to prevent abuse
		player->DisableSpawnProtection();
		return;

	case 42:
		// Faster getting-up like on 0.3z R2
		player->SetAnim(0, 37);
		player->SetAnim(0, 137);
		return;
	}
}

static uint8_t OnPlayerMessage(int32_t playerId, const char* message)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_HASRETVAL);
	LOG_INFO("*CHAT* %s: \"%s\"", player->m_name, message);

	switch (*message)
	{
	case '!':
		return playerCmdManager->HandlePlayerTextInput(player, message + 1, '!');
	case '\\':
		return !playerManager->TeamChat(player, message + 1);
	default:
		return 1;
	}
}

static uint8_t OnPlayerCommand(int32_t playerId, const char* message)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_HASRETVAL);
	LOG_INFO("*COMMAND* %s: \"%s\"", player->m_name, message);

	playerCmdManager->HandlePlayerTextInput(player, message, '/');
	return 1;
}

static uint8_t OnPlayerPrivateMessage(int32_t playerId, int32_t targetPlayerId, const char* message)
{
	Player* player;
	Player* targetPlayer;
	GET_PLAYER(player, playerId, CALLBACK_HASRETVAL);
	GET_PLAYER(targetPlayer, targetPlayerId, CALLBACK_HASRETVAL);

	if (targetPlayer == player)
	{
		// Ha ha. So funny.
		++player->m_selfPMAttemptCount;
		if (player->m_selfPMAttemptCount >= 10)     { message = "You cannot PM yourself. Go buy a fucking friend!"; }
		else if (player->m_selfPMAttemptCount >= 5) { message = "You cannot PM yourself. Go buy a friend!";         }
		else                                        { message = "You cannot PM yourself.";                          }
		playerManager->Message(player, CHAT_TYPE_J4FERROR, message);
		return 0;
	}

	// I won't be a fucking snitch
	//LOG_INFO("*PM* %s -> %s: \"%s\"", player->m_name, targetPlayer->m_name, message);
	player->m_selfPMAttemptCount = 0;
	return 1;
}

static void OnPlayerKeyBindDown(int32_t playerId, int32_t bindId)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);

	if (bindId == 0) // VK_F4
	{
		// DiePos
		playerManager->Message(player, CHAT_TYPE_DEBUG,
			(player->m_data->m_lastDeathPosEnabled = !player->m_data->m_lastDeathPosEnabled) ?
			"You will spawn where you last died from now on." :
			"You will spawn at your class' default position from now on.");
	}
	else if ((bindId >= 1) && (bindId <= 6)) // J, U, H, K, N, M
	{
		const Vehicle* vehicle = player->GetVehicle();
		if (!vehicle || (player != vehicle->GetOccupant(0)) || player->IsDying()) { return; }

		if (bindId == 1) // J
		{
			// Toggle lights on or off
			vehicle->SetOption(vcmpVehicleOptionLights, !vehicle->GetOption(vcmpVehicleOptionLights));
			return;
		}

		static constexpr uint32_t lightIds[] =
		{
			VEHICLE_LIGHT_TAXI,       // U
			VEHICLE_LIGHT_HEAD_LEFT,  // H
			VEHICLE_LIGHT_HEAD_RIGHT, // K
			VEHICLE_LIGHT_TAIL_LEFT,  // N
			VEHICLE_LIGHT_TAIL_RIGHT  // M
		};
		uint32_t lightId = lightIds[bindId - 2];
		vehicle->SetSingleLightStatus(lightId, !vehicle->GetSingleLightStatus(lightId));
	}
	else { LOG_ERROR("Unhandled player key bind ID %" PRId32 " (%s).", bindId, player->m_name); }
}

// -----------------------------------------------------------------------------

static void OnVehicleCreate(int32_t vehicleId)
{
	Vehicle* vehicle;
	int x = vehicleManager->New(&vehicle, (vehicleId - 1));
	if (x != ENTITY_SUCCESS)
	{
		LOG_ERROR("Unable to allocate a new vehicle at index %" PRId32 " (%d).", (vehicleId - 1), x);
		vcmpFunctions->DeleteVehicle(vehicleId);
		return;
	}
}

static void OnVehicleDelete(int32_t vehicleId)
{
	Vehicle* vehicle;
	GET_VEHICLE(vehicle, vehicleId, CALLBACK_NORETVAL);
	vehicleManager->Delete(vehicle);
}

// -----------------------------------------------------------------------------

static void OnPickupCreate(int32_t pickupId)
{
	Pickup* pickup;
	int x = pickupManager->New(&pickup, pickupId);
	if (x != ENTITY_SUCCESS)
	{
		LOG_ERROR("Unable to allocate a new pickup at index %" PRId32 " (%d).", pickupId, x);
		vcmpFunctions->DeletePickup(pickupId);
		return;
	}
}

static void OnPickupDelete(int32_t pickupId)
{
	Pickup* pickup;
	GET_PICKUP(pickup, pickupId, CALLBACK_NORETVAL);
	pickupManager->Delete(pickup);
}

static void OnPickupPicked(int32_t pickupId, int32_t playerId)
{
	Player* player;
	Pickup* pickup;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
	GET_PICKUP(pickup, pickupId, CALLBACK_NORETVAL);

	Player* owner = pickup->m_owner;
	if (player->GetVehicle() || !owner) { return; }

	owner->DeleteDeathPickup(pickup);
	playerManager->PlaySound(player, 361);
	playerManager->PlaySound(player, 362);
	playerManager->PlaySound(player, 363);
}

// -----------------------------------------------------------------------------

static void OnCheckpointEntered(int32_t checkPointId, int32_t playerId)
{
	Player* player;
	GET_PLAYER(player, playerId, CALLBACK_NORETVAL);
}

// -----------------------------------------------------------------------------

static void OnEntityPoolChange(vcmpEntityPool entityType, int32_t entityId, uint8_t isDeleted)
{
	switch (entityType)
	{
	case vcmpEntityPoolVehicle:
		(isDeleted ? OnVehicleDelete : OnVehicleCreate)(entityId);
		return;
	case vcmpEntityPoolPickup:
		(isDeleted ? OnPickupDelete : OnPickupCreate)(entityId);
		return;
	}
}

// -----------------------------------------------------------------------------

uint32_t VcmpPluginInit(PluginFuncs* pluginFuncs, PluginCallbacks* pluginCalls, PluginInfo* pluginInfo)
{
	// Seed the random number generator with a unique value every time
	// the server starts up. This is a common hack amongst programmers
	srand((unsigned int)time());

	// Set up plugin info
	static_assert(sizeof(SERVER_NAME) <= sizeof(pluginInfo->name));
	strcpy(pluginInfo->name, SERVER_NAME);
	pluginInfo->apiMajorVersion = PLUGIN_API_MAJOR;
	pluginInfo->apiMinorVersion = PLUGIN_API_MINOR;

	// Hook into the server
	vcmpFunctions = pluginFuncs;

	// Set up plugin callbacks
	pluginCalls->OnServerInitialise          = OnServerInitialise;
	pluginCalls->OnServerFrame               = OnServerFrame;
	pluginCalls->OnPlayerConnect             = OnPlayerConnect;
	pluginCalls->OnPlayerDisconnect          = OnPlayerDisconnect;
	pluginCalls->OnClientScriptData          = OnClientScriptData;
	pluginCalls->OnPlayerRequestClass        = OnPlayerRequestClass;
	pluginCalls->OnPlayerRequestSpawn        = OnPlayerRequestSpawn;
	pluginCalls->OnPlayerSpawn               = OnPlayerSpawn;
	pluginCalls->OnPlayerDeath               = OnPlayerDeath;
	pluginCalls->OnPlayerRequestEnterVehicle = OnPlayerRequestEnterVehicle;
	pluginCalls->OnPlayerEnterVehicle        = OnPlayerEnterVehicle;
	pluginCalls->OnPlayerExitVehicle         = OnPlayerExitVehicle;
	pluginCalls->OnPlayerActionChange        = OnPlayerActionChange;
	pluginCalls->OnPlayerMessage             = OnPlayerMessage;
	pluginCalls->OnPlayerCommand             = OnPlayerCommand;
	pluginCalls->OnPlayerPrivateMessage      = OnPlayerPrivateMessage;
	pluginCalls->OnPlayerKeyBindDown         = OnPlayerKeyBindDown;
	pluginCalls->OnPickupPicked              = OnPickupPicked;
	pluginCalls->OnCheckpointEntered         = OnCheckpointEntered;
	pluginCalls->OnEntityPoolChange          = OnEntityPoolChange;

	return 1;
}
