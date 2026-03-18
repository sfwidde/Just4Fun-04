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

// Thx Murdock:
// https://forum.vc-mp.org/index.php?topic=7564.0
#define VEHICLE_LIGHT_HEAD_LEFT  ((uint32_t)0x001)
#define VEHICLE_LIGHT_HEAD_RIGHT ((uint32_t)0x004)
#define VEHICLE_LIGHT_TAIL_LEFT  ((uint32_t)0x010)
#define VEHICLE_LIGHT_TAIL_RIGHT ((uint32_t)0x040)
#define VEHICLE_LIGHT_TAXI       ((uint32_t)0x100)

class Vehicle : public Entity
{
public:
	const int32_t m_vcmpPoolId; // Vehicle IDs start off at 1 due to backward compatibility with R2
private:
	Vector4       m_rotation;

public:
	Vehicle(int32_t vehicleId);
	~Vehicle();

	void           Fix()                                               const;
	void           SetOption(int option, bool toggle)                  const override { vcmpFunctions->SetVehicleOption(m_vcmpPoolId, (vcmpVehicleOption)option, toggle);       }
	void           SetHealth(float health)                             const override { vcmpFunctions->SetVehicleHealth(m_vcmpPoolId, health);                                  }
	void           SetImmunityFlags(uint32_t flags)                    const override { vcmpFunctions->SetVehicleImmunityFlags(m_vcmpPoolId, flags);                            }
	void           SetPosition(const Vector3& position)                const override { vcmpFunctions->SetVehiclePosition(m_vcmpPoolId, position.x, position.y, position.z, 0); }
	void           SetSingleLightStatus(uint32_t lightId, bool status) const;
	bool           GetOption(int option)                               const override { return !!vcmpFunctions->GetVehicleOption(m_vcmpPoolId, (vcmpVehicleOption)option);      }
	int32_t        GetWorld()                                          const override { return vcmpFunctions->GetVehicleWorld(m_vcmpPoolId);                                    }
	int32_t        GetModel()                                          const override { return vcmpFunctions->GetVehicleModel(m_vcmpPoolId);                                    }
	Player*        GetOccupant(int32_t slotId)                         const;
	float          GetHealth()                                         const override { return vcmpFunctions->GetVehicleHealth(m_vcmpPoolId);                                   }
	const Vector3& GetPosition()                                             override;
	const Vector4& GetRotation();
	bool           GetSingleLightStatus(uint32_t lightId)              const;
};

// -----------------------------------------------------------------------------

#define MAX_VEHICLES 256

extern class VehicleManager : public EntityManager<Vehicle, MAX_VEHICLES>
{
public:
	VehicleManager();
	~VehicleManager();
} *vehicleManager;
