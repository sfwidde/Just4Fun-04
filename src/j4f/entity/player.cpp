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

#include "player.hpp"
#include "../logger.hpp"
#include "../stream.hpp"
#include "../callbacks/timercallbacks.hpp"
#include "../assert.hpp"
#include <inttypes.h>
#include <util/string.hpp>
#include <util/common.hpp>
#include <stdarg.h>
#include <util/io.hpp>

PlayerData::PlayerData()
{
	LOG_DEBUG("PlayerData::PlayerData()");

	m_lastDeathPosEnabled = true;
	m_killingSpree = 0;
	m_spawnWeaponCount = 0;
}

PlayerData::~PlayerData()
{
	LOG_DEBUG("PlayerData::~PlayerData()");
}

// -----------------------------------------------------------------------------

//static constexpr Vector4 checkpointTpCoords[] =
//{
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{},
//	{}
//};

Player::Player(int32_t playerId) :
	Entity(playerId),
	m_deathPickups()
{
	LOG_DEBUG("Player::Player(%" PRId32 ")", m_id);

	vcmpFunctions->GetPlayerName(m_id, m_name, MAX_PLAYER_NAME);
	vcmpFunctions->GetPlayerIP(m_id, m_ipv4, MAX_PLAYER_IPV4);
	vcmpFunctions->GetPlayerUID(m_id, m_uidv1, MAX_PLAYER_UIDV1);
	vcmpFunctions->GetPlayerUID2(m_id, m_uidv2, MAX_PLAYER_UIDV2);

	// If non-existent, create player's session data; otherwise,
	// retrieve whatever data previously belonged to them
	// and make it active in both cases
	m_data = &playerManager->RetrievePlayerData(this);
	m_data->SetActiveStatus(true);

	m_deathPickupsTimer = nullptr;
	m_spawnProtectionTimer = nullptr;
	m_cmdProcessTimer = nullptr;
	m_lastWeaponSlotId = -1;
	m_selfPMAttemptCount = 0; // Easter egg
	m_isMoving = false;
}

Player::~Player()
{
	LOG_DEBUG("Player::~Player(%" PRId32 ")", m_id);

	DeleteDeathPickup();
	DisableSpawnProtection();
	ClearCmdProcessTimer();

	// Make player's session data go inactive
	m_data->SetActiveStatus(false);
}

bool Player::IsNameValid() const
{
	return
		!StrToInt32(nullptr, m_name) && // Name is not an int
		StrCaseCmp(m_name, "off") &&
		StrCaseCmp(m_name, "no") &&
		StrCaseCmp(m_name, "false") &&
		StrCaseCmp(m_name, "on") &&
		StrCaseCmp(m_name, "yes") &&
		StrCaseCmp(m_name, "true") &&
		StrCaseCmp(m_name, "all") &&
		StrCaseCmp(m_name, "clear");
}

bool Player::IncKillingSpree() const
{
	int& spree = m_data->m_killingSpree;
	if ((++spree) % 5) { return false; }

	static constexpr char kek[] = "!!!";
	int i = ((int)GetArraySize(kek) - 2 - (spree / 25));
	playerManager->Message(nullptr, CHAT_TYPE_INFO, "* %s is on a killing spree of %d%s", m_name, spree, (i >= 0) ? (kek + i) : kek);
	playerManager->Announce(this, 3, "\n \n \n \n \n \n ~o~Killing Spree!");
	return true;
}

void Player::EndKillingSpree(const Player* killer) const
{
	int& spree = m_data->m_killingSpree;
	if (spree >= 5)
	{
		if (killer)
		{
			playerManager->Message(nullptr, CHAT_TYPE_INFO,
				"* %s has ended %s's killing spree of %d!",
				killer->m_name, m_name, spree);
		}
		else
		{
			playerManager->Message(nullptr, CHAT_TYPE_INFO,
				"* %s has ended their own killing spree of %d!",
				m_name, spree);
		}
	}
	spree = 0;
}

void Player::DeleteDeathPickup(Pickup* pickup)
{
	int n = 0; // Number of remaining pickups after deletion
	for (Pickup*& p : m_deathPickups)
	{
		if (!p) { continue; }

		// All pickups
		if (!pickup)
		{
		deletePickup:
			vcmpFunctions->DeletePickup(p->m_id);
			p = nullptr;
			continue;
		}
		// Single pickup
		if (p == pickup) { goto deletePickup; }

		// This pickup remains unchanged
		++n;
	}

	// There is no point in keeping this timer as no more pickups left
	if (!n && m_deathPickupsTimer)
	{
		timerManager->Delete(m_deathPickupsTimer);
		m_deathPickupsTimer = nullptr;
	}
}

void Player::EnableSpawnProtection()
{
	DisableSpawnProtection();
	SetImmunityFlags(-1); // ALL FLAGS
	SetColor(Color(64, 64, 64));
	timerManager->New(&m_spawnProtectionTimer, TimerCallback_DisablePlayerSpawnProtection, 3.0f, "i", (int)m_id);
}

void Player::DisableSpawnProtection()
{
	if (!m_spawnProtectionTimer) { return; }

	SetImmunityFlags(0);
	SetColor(GetTeamColor(GetTeam()));
	timerManager->Delete(m_spawnProtectionTimer);
	m_spawnProtectionTimer = nullptr;
}

void Player::ClearCmdProcessTimer()
{
	if (!m_cmdProcessTimer) { return; }

	timerManager->Delete(m_cmdProcessTimer);
	m_cmdProcessTimer = nullptr;
}

void Player::HandleDeathCoords(Stream& s)
{
	uint8_t hasData;
	s.ReadByte(hasData);
	if (!hasData)
	{
		m_data->m_lastDeathPos.Invalidate();
		return;
	}

	s.ReadFloat(m_data->m_lastDeathPos.x);
	s.ReadFloat(m_data->m_lastDeathPos.y);
	s.ReadFloat(m_data->m_lastDeathPos.z);
	// We don't want our player to rage-quit the server forever out of frustration
	// because they can't get out of the water even if they reconnect do we lmao
	if ((m_data->m_lastDeathPos.z - 1.0f) <= vcmpFunctions->GetWaterLevel())
	{
		m_data->m_lastDeathPos.Invalidate();
	}

	DeleteDeathPickup();
	if (!GetVehicle()) // This check doesn't work but we keep it just in case it ever does
	{
		Pickup* pickup;
		Vector3 pickupPos;
		int32_t modelId;
		int32_t worldId = GetWorld();
		// All possible weapon slots
		for (int32_t i = WEAPON_SLOT_UNARMED; i <= WEAPON_SLOT_SNIPERRIFLE; ++i)
		{
			modelId = FindWeapon(GetWeaponAtSlot(i)).modelId;
			s.ReadFloat(pickupPos.x);
			s.ReadFloat(pickupPos.y);
			s.ReadFloat(pickupPos.z);
			if ((modelId != WEAPON_MODEL_NONE) && !pickupManager->FindPickupWithinRange(modelId, pickupPos, 5.0f))
			{
				pickup = pickupManager->Get(vcmpFunctions->CreatePickup(
					modelId, worldId, 0, pickupPos.x, pickupPos.y, pickupPos.z, 255, 0
				));
				if (pickup)
				{
					pickup->m_owner = this;
					m_deathPickups[i] = pickup;
				}
			}
		}
		timerManager->New(&m_deathPickupsTimer, TimerCallback_DeletePlayerDeathPickups, 20.0f, "i", (int)m_id);
	}
}

void Player::HandleOnMove(Stream& s)
{
	uint8_t b;
	s.ReadByte(b);
	m_isMoving = !!b;

	if (m_isMoving && m_cmdProcessTimer)
	{
		ClearCmdProcessTimer();
		playerManager->Message(this, CHAT_TYPE_J4FERROR, "Command process aborted as you moved from your initial position.");
	}
}

void Player::AddCash(int32_t amount) const
{
	int32_t balance = vcmpFunctions->GetPlayerMoney(m_id);
	amount += balance;
	if (amount < 0) { amount = 0; }
	if (amount == balance) { return; }

	vcmpFunctions->SetPlayerMoney(m_id, amount);
	playerManager->Event(this, (amount > balance) ? CHAT_TYPE_ME : CHAT_TYPE_J4FERROR, "$%+" PRId32, (amount - balance));
}

void Player::AddHealth(float amount) const
{
	float health = GetHealth();
	amount += health;
	if (amount < 0.0f) { amount = 0.0f; }
	else if (amount > 200.0f) { amount = 200.0f; }
	if (amount == health) { return; }

	SetHealth(amount);
	playerManager->Event(this, (amount > health) ? CHAT_TYPE_ME : CHAT_TYPE_J4FERROR, "%+.f%% HP", (amount - health));
}

int Player::RemoveWeapon(int32_t weaponId) const
{
	int n = 0;
	int32_t slotWeaponId;
	for (int32_t i = WEAPON_SLOT_UNARMED; i <= WEAPON_SLOT_SNIPERRIFLE; ++i)
	{
		slotWeaponId = GetWeaponAtSlot(i);
		if (slotWeaponId != WEAPON_FIST && (weaponId == WEAPON_NONE || slotWeaponId == weaponId))
		{
			vcmpFunctions->RemovePlayerWeapon(m_id, slotWeaponId);
			++n;
		}
	}
	return n;
}

const Vector3& Player::GetPosition()
{
	vcmpFunctions->GetPlayerPosition(m_id, &m_position.x, &m_position.y, &m_position.z);
	return m_position;
}

// -----------------------------------------------------------------------------

static constexpr uint32_t chatColors[] =
{
	// CHAT_TYPE_*
	0xFFFFFFFF, // *_CHAT
	0x377DFFFF, // *_INFO
	0x04A36BFF, // *_DEBUG
	0xDE3737FF, // *_TEAM
	0xCCA36BFF, // *_ME
	0xFF96E1FF, // *_J4FINFO
	0xFF0000FF  // *_J4FERROR
};

PlayerManager::PlayerManager()
{
	LOG_DEBUG("PlayerManager::PlayerManager()");
}

PlayerManager::~PlayerManager()
{
	LOG_DEBUG("PlayerManager::~PlayerManager()");
}

void PlayerManager::SendStream(const Player* player, const Stream& stream) const
{
	// Specific player
	if (player)
	{
		vcmpFunctions->SendClientScriptData(player->m_id, stream.m_data, stream.m_dataSize);
		return;
	}

	// Everyone on the server
	for (int i = 0; i < MAX_PLAYERS; ++i)
	{
		player = m_entities[i];
		if (player)
		{
			vcmpFunctions->SendClientScriptData(player->m_id, stream.m_data, stream.m_dataSize);
		}
	}
}

void PlayerManager::Message(const Player* player, ChatMessageType messageType, const char* format, ...) const
{
	char message[MAX_CHAT_MESSAGE];
	va_list ap;
	va_start(ap, format);
	vsnprintf(message, MAX_CHAT_MESSAGE, format, ap);
	va_end(ap);

	// Specific player
	if (player)
	{
		vcmpFunctions->SendClientMessage(player->m_id, chatColors[messageType], "** pm >> %s", message);
		return;
	}

	// Everyone on the server
	for (int i = 0; i < MAX_PLAYERS; ++i)
	{
		player = m_entities[i];
		if (player)
		{
			vcmpFunctions->SendClientMessage(player->m_id, chatColors[messageType], "%s", message);
		}
	}
}

void PlayerManager::MessageAlt(const Player* player, ChatMessageType messageType, const char* format, ...) const
{
	ASSERT(player, "%s() is meant to be used on a valid player instance.", __func__);
	char message[MAX_CHAT_MESSAGE];
	va_list ap;
	va_start(ap, format);
	vsnprintf(message, MAX_CHAT_MESSAGE, format, ap);
	va_end(ap);

	vcmpFunctions->SendClientMessage(player->m_id, chatColors[messageType], "%s", message);
}

bool PlayerManager::TeamChat(const Player* player, const char* message) const
{
	if (!*message) { return false; }

	BYTE teamId = player->GetTeam();
	uint32_t color = player->GetColor().GetAsUInt(COLOR_RGB);
	for (const Player* plr : m_entities)
	{
		if (plr && (plr != player) && (plr->GetTeam() == teamId))
		{
			MessageAlt(plr, CHAT_TYPE_TEAM, "[#%06" PRIX32 "]%s[$FF]: %s", color, player->m_name, message);
		}
	}
	MessageAlt(player, CHAT_TYPE_TEAM, "Team Chat: %s", message);
	return true;
}

void PlayerManager::Event(const Player* player, ChatMessageType messageType, const char* format, ...) const
{
	char message[MAX_EVENT_MESSAGE];
	va_list ap;
	va_start(ap, format);
	vsnprintf(message, MAX_EVENT_MESSAGE, format, ap);
	va_end(ap);

	Color color(chatColors[messageType]);
	Stream s;
	s.WriteInt(STREAM_ID_EVENTBOX_MESSAGE);
	s.WriteByte(color.r);
	s.WriteByte(color.g);
	s.WriteByte(color.b);
	s.WriteString(message);
	SendStream(player, s);
}

void PlayerManager::Announce(const Player* player, int32_t type, const char* format, ...) const
{
	char message[MAX_ANNOUNCE_MESSAGE];
	va_list ap;
	va_start(ap, format);
	vsnprintf(message, MAX_ANNOUNCE_MESSAGE, format, ap);
	va_end(ap);

	// Specific player
	if (player)
	{
		vcmpFunctions->SendGameMessage(player->m_id, type, "%s", message);
		return;
	}

	// Everyone on the server
	for (int i = 0; i < MAX_PLAYERS; ++i)
	{
		player = m_entities[i];
		if (player)
		{
			vcmpFunctions->SendGameMessage(player->m_id, type, "%s", message);
		}
	}
}

void PlayerManager::PlaySound(const Player* player, int32_t soundId) const
{
	// Specific player
	if (player)
	{
		vcmpFunctions->PlaySound(player->GetUniqueWorld(), soundId, NAN, NAN, NAN);
		return;
	}

	// Everyone on the server
	for (int i = 0; i < MAX_PLAYERS; ++i)
	{
		player = m_entities[i];
		if (player)
		{
			vcmpFunctions->PlaySound(player->GetUniqueWorld(), soundId, NAN, NAN, NAN);
		}
	}
}

Player* PlayerManager::FindPlayer(const char* nameOrId) const
{
	// By ID
	int32_t playerId;
	if (StrToInt32(&playerId, nameOrId)) { return Get(playerId); }

	// By name
	for (Player* player : m_entities)
	{
		if (player && StrCaseStr(player->m_name, nameOrId))
		{
			return player;
		}
	}
	return nullptr;
}

PlayerData& PlayerManager::RetrievePlayerData(const Player* player)
{
	// A little clunky approach but it works for now
	char* lowerPlayerName = StrTransform(StrDup(player->m_name), STRTRANSFORM_LOWERCASE);
	std::string key = lowerPlayerName;
	delete[] lowerPlayerName;
	// We always have data to return regardless. This is because of how
	// std::unordered_map behaves when accessing a non-existent key
	return m_playerDataPool[key];
}

int PlayerManager::PerformPlayerDataCleanup()
{
	time_t currentTimestamp = time();
	return (int)std::erase_if(m_playerDataPool, [&](const auto& pair)
		{
			const PlayerData& data = pair.second;
			// Data hasn't been active for 1 hour or more
			return ((data.m_lastActiveTimestamp != INVALID_TIMESTAMP) &&
				(difftime(currentTimestamp, data.m_lastActiveTimestamp) >= HOURS_TO_SECONDS(1)));
		});
}

// -----------------------------------------------------------------------------

Color GetTeamColor(BYTE teamId)
{
	// Iconic team colors <3 by SA:MP team
	static constexpr Color dwHudColors[] =
	{
		0x778899FF, // light slate grey
		0xFF8C13FF, // dark orange
		0xC715FFFF, // Medium violet red
		0x20B2AAFF, // sea green
		0xFFD720FF, // gold
		0xDC143CFF, // crimson
		0x6495EDFF, // cornflower blue
		0xFF1493FF, // deeppink
		0xF4A460FF, // sandy
		0xEE82EEFF, // violet
		0x8b4513FF, // chocolate
		0xf0e68cFF, // khaki
		0x148b8bFF, // dark cyan
		0x14ff7fFF, // spring green
		0x556b2fFF, // olive green
		0x191970FF // midnight blue
	};
	return (teamId < GetArraySize(dwHudColors)) ? dwHudColors[teamId] : 0xFFFFFFFF;
}
