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

#include "pickup.hpp"
#include "../logger.hpp"
#include <inttypes.h>

Pickup::Pickup(int32_t pickupId) : Entity(pickupId)
{
	LOG_DEBUG("Pickup::Pickup(%" PRId32 ")", m_id);

	m_owner = nullptr;
}

Pickup::~Pickup()
{
	LOG_DEBUG("Pickup::~Pickup(%" PRId32 ")", m_id);
}

const Vector3& Pickup::GetPosition()
{
	vcmpFunctions->GetPickupPosition(m_id, &m_position.x, &m_position.y, &m_position.z);
	return m_position;
}

// -----------------------------------------------------------------------------

PickupManager::PickupManager()
{
	LOG_DEBUG("PickupManager::PickupManager()");
}

PickupManager::~PickupManager()
{
	LOG_DEBUG("PickupManager::~PickupManager()");
}

Pickup* PickupManager::FindPickupWithinRange(int32_t modelId, const Vector3& position, float radius) const
{
	for (Pickup* pickup : m_entities)
	{
		if (pickup && (pickup->GetModel() == modelId) && (pickup->GetPosition().GetDistance(position) <= radius))
		{
			return pickup;
		}
	}
	return nullptr;
}
