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

#include "timercallbacks.hpp"
#include "../logger.hpp"
#include "../entity/player.hpp"
#include <util/math.hpp>
#include <util/time.hpp>
#include <util/common.hpp>

// -----------------------------------------------------------------------------

bool TimerCallback_DynamicWeatherChange(Timer* timer)
{
	// If and only if "lock" gets "unlocked", a "depressing" weather
	// shall be set when requested - they can't be simply left out
	// so this trickery makes them less likely
	static int32_t weatherLock = RandomInt32(0, 31);
	static constexpr int32_t shittyWeatherIds[] =
	{
		WEATHER_CLOUDY,
		WEATHER_THUNDERSTORM,
		WEATHER_FOGGY,
		WEATHER_RAINY
	};

	int32_t newWeatherId;
retry:
	// Generate a new, random weather
	newWeatherId = RandomInt32(WEATHER_SUNNY, WEATHER_RAINY);
	// Now we check if generated weather is any of those in our shitty list
	for (int32_t shittyWeatherId : shittyWeatherIds)
	{
		// We have no business here
		if (newWeatherId != shittyWeatherId) { continue; }
		// Either get the key right or else fuck off
		if (RandomInt32(0, 31) == weatherLock) { break; }
		// Do I have to repeat myself?
		goto retry;
	}

	char nextWeatherChange[SECONDS_BUFFER_SIZE];
	int32_t newInterval = RandomInt32(MINUTES_TO_SECONDS(10), HOURS_TO_SECONDS(1)); // 10m-1h
	ConvertSeconds(nextWeatherChange, SECONDS_BUFFER_SIZE, newInterval);

	vcmpFunctions->SetWeather(newWeatherId);
	timer->m_interval = (float)newInterval;
	LOG_INFO("Weather changed to %s. Next weather change in %s.", GetWeatherName(newWeatherId), nextWeatherChange);
	return false;
}

bool TimerCallback_DisplayHintMessage(Timer*)
{
	static constexpr const char* texts[] =
	{
		"Type /cmds to display a list of commands.",
		"Commands can be prefixed with '!' too! Try !cmds instead of /cmds.",
		"Don't want to spawn where you last died anymore? Press F4 to toggle this feature on or off.",
		"Low on health? Type /heal to heal yourself.",
		"Repair a wrecked vehicle by typing /fix.",
		"Type /wep to acquire any weapon(s) you want at any time!",
		"Ditch whatever weapons you have in hand with /disarm.",
		"Stuck in a flipped vehicle? /eject allows you to eject yourself from it.",
		"Tired of typing /wep every time you spawn? /spawnwep allows you to spawn with any weapons you choose!",
		"Type /goto to teleport to any desired player as long as they allow it.",
		"Likewise, forbid players from teleporting to you with /nogoto.",
		"Find and take any existing vehicle to your position with /vehicle.",
		"Manipulate a vehicle's individual lights with J, U, H, K, N and M keys."
	};
	static int index = 0;

	if (index > (int)(GetArraySize(texts) - 1)) { index = 0; } // Rewind when necessary
	playerManager->Message(nullptr, CHAT_TYPE_J4FINFO, texts[index++]);
	return false;
}

bool TimerCallback_PlayerDataCleanup(Timer*)
{
	int n = playerManager->PerformPlayerDataCleanup();
	if (n > 0) { LOG_INFO("Deleted %d inactive %s data.", n, (n != 1) ? "players" : "player"); }
	return false;
}

// -----------------------------------------------------------------------------

bool TimerCallback_DeletePlayerDeathPickups(Timer* timer)
{
	playerManager->Get(timer->GetInt(0))->DeleteDeathPickup();
	return false; // DeleteDeathPickup handled it
}

bool TimerCallback_DisablePlayerSpawnProtection(Timer* timer)
{
	playerManager->Get(timer->GetInt(0))->DisableSpawnProtection();
	return false; // DisableSpawnProtection handled it
}

// -----------------------------------------------------------------------------

bool TimerCallback_HealPlayer(Timer* timer)
{
	Player* player = playerManager->Get(timer->GetInt(0));

	// Returning true will end up deleting this timer anyway
	player->m_cmdProcessTimer = nullptr;

	if (player->GetHealth() >= 100.0f)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "Healing process aborted as you don't need to be healed anymore.");
		return true;
	}

	player->AddHealth(100.0f - player->GetHealth());
	playerManager->Message(nullptr, CHAT_TYPE_INFO, "%s has healed.", player->m_name);
	return true;
}

bool TimerCallback_FixPlayerVehicle(Timer* timer)
{
	Player* player = playerManager->Get(timer->GetInt(0));
	const Vehicle* vehicle = player->GetVehicle();

	player->m_cmdProcessTimer = nullptr;

	if (!vehicle)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "Vehicle repair process aborted as you are no longer in a vehicle.");
		return true;
	}

	float vehicleHealth = vehicle->GetHealth();
	if (vehicleHealth >= 1000.0f)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "Vehicle repair process aborted as your vehicle does not need to be fixed anymore.");
		return true;
	}
	if (vehicleHealth < 250.0f)
	{
		playerManager->Message(player, CHAT_TYPE_J4FERROR, "Vehicle repair process aborted as your vehicle is now on fire.");
		return true;
	}

	vehicle->Fix();
	playerManager->Message(nullptr, CHAT_TYPE_INFO, "%s has repaired their vehicle.", player->m_name);
	return true;
}

// -----------------------------------------------------------------------------
