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

#include "vehicle.hpp"
#include "../logger.hpp"
#include "player.hpp"
#include <inttypes.h>
#include <util/common.hpp>

Vehicle::Vehicle(int32_t vehicleId) :
	Entity(vehicleId),
	m_vcmpPoolId(vehicleId + 1)
{
	LOG_DEBUG("Vehicle::Vehicle(%" PRId32 ")", m_id);
}

Vehicle::~Vehicle()
{
	LOG_DEBUG("Vehicle::~Vehicle(%" PRId32 ")", m_id);
}

void Vehicle::Fix() const
{
	SetHealth(1000.0f);
	vcmpFunctions->SetVehicleDamageData(m_vcmpPoolId, 0);
}

void Vehicle::SetSingleLightStatus(uint32_t lightId, bool status) const
{
	uint32_t flags = vcmpFunctions->GetVehicleLightsData(m_vcmpPoolId);
	vcmpFunctions->SetVehicleLightsData(m_vcmpPoolId, status ? ADD_FLAGS(flags, lightId) : CLEAR_FLAGS(flags, lightId));
}

Player* Vehicle::GetOccupant(int32_t slotId) const
{
	return playerManager->Get(vcmpFunctions->GetVehicleOccupant(m_vcmpPoolId, slotId));
}

const Vector3& Vehicle::GetPosition()
{
	vcmpFunctions->GetVehiclePosition(m_vcmpPoolId, &m_position.x, &m_position.y, &m_position.z);
	return m_position;
}

const Vector4& Vehicle::GetRotation()
{
	vcmpFunctions->GetVehicleRotation(m_vcmpPoolId, &m_rotation.x, &m_rotation.y, &m_rotation.z, &m_rotation.w);
	return m_rotation;
}

bool Vehicle::GetSingleLightStatus(uint32_t lightId) const
{
	uint32_t flags = vcmpFunctions->GetVehicleLightsData(m_vcmpPoolId);
	return HAS_ANY_FLAGS(flags, lightId);
}

// -----------------------------------------------------------------------------

VehicleManager::VehicleManager()
{
	LOG_DEBUG("VehicleManager::VehicleManager()");
}

VehicleManager::~VehicleManager()
{
	LOG_DEBUG("VehicleManager::~VehicleManager()");
}
