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

class Pickup : public Entity
{
public:
	Player* m_owner;

	Pickup(int32_t pickupId);
	~Pickup();

	void           SetOption(int option, bool toggle)   const override { vcmpFunctions->SetPickupOption(m_id, (vcmpPickupOption)option, toggle);     }
	void           SetHealth(float health)              const override {                                                                             }
	void           SetImmunityFlags(uint32_t flags)     const override {                                                                             }
	void           SetPosition(const Vector3& position) const override { vcmpFunctions->SetPickupPosition(m_id, position.x, position.y, position.z); }
	bool           GetOption(int option)                const override { return !!vcmpFunctions->GetPickupOption(m_id, (vcmpPickupOption)option);    }
	int32_t        GetWorld()                           const override { return vcmpFunctions->GetPickupWorld(m_id);                                 }
	int32_t        GetModel()                           const override { return vcmpFunctions->GetPickupModel(m_id);                                 }
	float          GetHealth()                          const override { return NAN;                                                                 }
	const Vector3& GetPosition()                              override;
};

// -----------------------------------------------------------------------------

#define MAX_PICKUPS 512

extern class PickupManager : public EntityManager<Pickup, MAX_PICKUPS>
{
public:
	PickupManager();
	~PickupManager();

	Pickup* FindPickupWithinRange(int32_t modelId, const Vector3& position, float radius) const;
} *pickupManager;
