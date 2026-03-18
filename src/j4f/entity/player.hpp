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

#include "entity.hpp"
#include "pickup.hpp"
#include "../timer.hpp"
#include "vehicle.hpp"
#include <util/time.hpp>
#include <util/common.hpp>
#include <unordered_map>
#include <string>

// 24 - 16 - 41 - 41 - 9
#define MAX_PLAYER_NAME    24
#define MAX_PLAYER_IPV4    16
#define MAX_PLAYER_UIDV1   41
#define MAX_PLAYER_UIDV2   MAX_PLAYER_UIDV1
#define MAX_PLAYER_WEAPONS ((int)WEAPON_SLOT_SNIPERRIFLE + 1)

// -----------------------------------------------------------------------------

class PlayerData
{
public:
	const WeaponInfo* m_spawnWeapons[MAX_PLAYER_WEAPONS];
	time_t            m_lastActiveTimestamp;
	Vector3           m_lastDeathPos;
	int               m_killingSpree;
	int               m_spawnWeaponCount;
	bool              m_lastDeathPosEnabled;

	PlayerData();
	~PlayerData();

	void SetActiveStatus(bool status) { m_lastActiveTimestamp = (status ? INVALID_TIMESTAMP : time()); }
};

// -----------------------------------------------------------------------------

class Player : public Entity
{
public:
	PlayerData* m_data;
private:
	Pickup*     m_deathPickups[MAX_PLAYER_WEAPONS];
	Timer*      m_deathPickupsTimer;
	Timer*      m_spawnProtectionTimer;
public:
	Timer*      m_cmdProcessTimer;
	int32_t     m_lastWeaponSlotId;
	int         m_selfPMAttemptCount;
	bool        m_isMoving;
	char        m_name[MAX_PLAYER_NAME];
	char        m_ipv4[MAX_PLAYER_IPV4];
	char        m_uidv1[MAX_PLAYER_UIDV1];
	char        m_uidv2[MAX_PLAYER_UIDV2];

	Player(int32_t playerId);
	~Player();

	bool IsNameValid() const;
	bool IncKillingSpree() const;
	void EndKillingSpree(const Player* killer = nullptr) const;
	void DeleteDeathPickup(Pickup* pickup = nullptr);
	void EnableSpawnProtection();
	void DisableSpawnProtection();
	void ClearCmdProcessTimer();
	void HandleDeathCoords(Stream& s);
	void HandleOnMove(Stream& s);

	void           Kick()                                          const          { vcmpFunctions->KickPlayer(m_id);                                            }
	void           AddCash(int32_t amount)                         const;
	void           AddHealth(float amount)                         const;
	void           GiveWeapon(int32_t weaponId, int32_t ammo)      const          { vcmpFunctions->GivePlayerWeapon(m_id, weaponId, ammo);                      }
	void           RemoveFromVehicle()                             const          { vcmpFunctions->RemovePlayerFromVehicle(m_id);                               }
	int            RemoveWeapon(int32_t weaponId = WEAPON_NONE)    const;
	void           SetOption(int option, bool toggle)              const override { vcmpFunctions->SetPlayerOption(m_id, (vcmpPlayerOption)option, toggle);     }
	void           SetColor(Color color)                           const          { vcmpFunctions->SetPlayerColour(m_id, color.GetAsUInt(COLOR_RGB));           }
	void           SetHealth(float health)                         const override { vcmpFunctions->SetPlayerHealth(m_id, health);                               }
	void           SetArmor(float armor)                           const          { vcmpFunctions->SetPlayerArmour(m_id, armor);                                }
	void           SetImmunityFlags(uint32_t flags)                const override { vcmpFunctions->SetPlayerImmunityFlags(m_id, flags);                         }
	void           SetPosition(const Vector3& position)            const override { vcmpFunctions->SetPlayerPosition(m_id, position.x, position.y, position.z); }
	void           SetHeading(float angle)                         const          { vcmpFunctions->SetPlayerHeading(m_id, angle);                               }
	void           SetWeapon(int32_t weaponId, int32_t ammo)       const          { vcmpFunctions->SetPlayerWeapon(m_id, weaponId, ammo);                       }
	void           SetWeaponSlot(int32_t slotId)                   const          { vcmpFunctions->SetPlayerWeaponSlot(m_id, slotId);                           }
	void           SetAnim(int32_t groupId, int32_t animId)        const          { vcmpFunctions->SetPlayerAnimation(m_id, groupId, animId);                   }
	bool           IsSpawned()                                     const          { return !!vcmpFunctions->IsPlayerSpawned(m_id);                              }
	bool           IsDying()                                       const          { return IsSpawned() && (GetHealth() == 0.0f);                                }
	bool           GetOption(int option)                           const override { return !!vcmpFunctions->GetPlayerOption(m_id, (vcmpPlayerOption)option);    }
	int32_t        GetWorld()                                      const override { return vcmpFunctions->GetPlayerWorld(m_id);                                 }
	int32_t        GetUniqueWorld()                                const          { return vcmpFunctions->GetPlayerUniqueWorld(m_id);                           }
	BYTE           GetTeam()                                       const          { return (BYTE)vcmpFunctions->GetPlayerTeam(m_id);                            }
	int32_t        GetModel()                                      const override { return vcmpFunctions->GetPlayerSkin(m_id);                                  }
	Color          GetColor()                                      const          { return Color(vcmpFunctions->GetPlayerColour(m_id), COLOR_RGB);              }
	float          GetHealth()                                     const override { return vcmpFunctions->GetPlayerHealth(m_id);                                }
	float          GetArmor()                                      const          { return vcmpFunctions->GetPlayerArmour(m_id);                                }
	const Vector3& GetPosition()                                         override;
	float          GetHeading()                                    const          { return vcmpFunctions->GetPlayerHeading(m_id);                               }
	Vehicle*       GetVehicle()                                    const          { return vehicleManager->Get(vcmpFunctions->GetPlayerVehicleId(m_id) - 1);    }
	int32_t        GetWeaponSlot()                                 const          { return vcmpFunctions->GetPlayerWeaponSlot(m_id);                            }
	int32_t        GetWeaponAtSlot(int32_t slotId)                 const          { return vcmpFunctions->GetPlayerWeaponAtSlot(m_id, slotId);                  }
};

// -----------------------------------------------------------------------------

#define MAX_PLAYERS          32
#define MAX_CHAT_MESSAGE     256
#define MAX_EVENT_MESSAGE    128
#define MAX_ANNOUNCE_MESSAGE 64

enum ChatMessageType
{
	// Bundled with 0.3z R2
	CHAT_TYPE_CHAT,
	CHAT_TYPE_INFO,
	CHAT_TYPE_DEBUG,
	CHAT_TYPE_TEAM,
	CHAT_TYPE_ME,
	// Just4Fun-specific
	CHAT_TYPE_J4FINFO,
	CHAT_TYPE_J4FERROR
};

extern class PlayerManager : public EntityManager<Player, MAX_PLAYERS>
{
private:
	std::unordered_map<std::string, PlayerData> m_playerDataPool;

public:
	PlayerManager();
	~PlayerManager();

	void    SendStream(const Player* player, const Stream& stream) const;
	void    Message(const Player* player, ChatMessageType messageType, const char* format, ...) const;
	void    MessageAlt(const Player* player, ChatMessageType messageType, const char* format, ...) const; // W/o prefix
	bool    TeamChat(const Player* player, const char* message) const;
	void    Event(const Player* player, ChatMessageType messageType, const char* format, ...) const;
	void    Announce(const Player* player, int32_t type, const char* format, ...) const;
	void    PlaySound(const Player* player, int32_t soundId) const;
	Player* FindPlayer(const char* nameOrId) const;

	PlayerData& RetrievePlayerData(const Player* player);
	int PerformPlayerDataCleanup();
} *playerManager;

// -----------------------------------------------------------------------------

Color GetTeamColor(BYTE teamId);
