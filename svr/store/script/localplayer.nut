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

localPlayer <-
{
	instance     = null,
	position     = null,
	isMoving     = false,
	lastPosition = null,
	lastDistance = 0.0
};

function localPlayer::Initialize()
{
	instance = ::World.FindLocalPlayer();
	position = instance.Position;
	lastPosition = ::Vector(position);
}

function localPlayer::OnMove()
{
	local s;
	local dist = position.Distance(lastPosition);
	if (dist >= 0.5)
	{
		if (!isMoving)
		{
			isMoving = true;

			s = ::Stream();
			s.WriteInt(STREAM_ID_ON_MOVE);
			s.WriteByte(1); // true
			::Server.SendData(s);
		}
		lastPosition = ::Vector(position);
	}
	else if ((dist == lastDistance) && isMoving)
	{
		isMoving = false;

		s = ::Stream();
		s.WriteInt(STREAM_ID_ON_MOVE);
		s.WriteByte(0); // false
		::Server.SendData(s);
	}
	lastDistance = dist;
}

// -----------------------------------------------------------------------------

function localPlayer::GenerateDeathCoords()
{
	local s = ::Stream();
	s.WriteInt(STREAM_ID_DEATH_COORDS);

	// Attempt to find nearest ground (-300m max.) right beneath the local player
	local rt = ::RayTrace(position, position + ::Vector(0.0, 0.0, -300.0), RAY_BUILDING | RAY_OBJECT);
	if (!rt.Collided)
	{
		s.WriteByte(0); // No data
		::Server.SendData(s);
		return;
	}

	local startPos = rt.Position + ::Vector(0.0, 0.0, 1.0);
	s.WriteByte(1); // Has data
	// Server acknowledges where player died -- used for diepos
	s.WriteFloat(startPos.X);
	s.WriteFloat(startPos.Y);
	s.WriteFloat(startPos.Z);

	// All possible weapon slots
	for (local i = WEAPON_SLOT_UNARMED, endPos; i <= WEAPON_SLOT_SNIPERRIFLE; ++i)
	{
		do
		{
			endPos = startPos + ::Vector(::RandomFloat(-2.5, 2.5), ::RandomFloat(-2.5, 2.5), 0.0); // Offset
			// Make sure we create a pickup that goes through no wall
			rt = ::RayTrace(startPos, endPos, RAY_BUILDING | RAY_OBJECT);
			if (rt.Collided) { endPos = rt.Position; }

			// In case we're close to an edge...
			rt = ::RayTrace(endPos, endPos + ::Vector(0.0, 0.0, -10.0), RAY_BUILDING | RAY_OBJECT);
		}
		// Re-generate coords because edge-to-ground height difference is too significative
		while (!rt.Collided);

		// This coord fulfills our requirements
		s.WriteFloat(rt.Position.X);
		s.WriteFloat(rt.Position.Y);
		s.WriteFloat(rt.Position.Z + 0.75);
	}

	::Server.SendData(s);
}
