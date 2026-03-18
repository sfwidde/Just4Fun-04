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

#include "entity.hpp"
//#include "../logger.hpp"
//#include <inttypes.h>

Entity::Entity(int32_t entityId) : m_id(entityId)
{
	//LOG_DEBUG("Entity::Entity(%" PRId32 ")", m_id);
}

Entity::~Entity()
{
	//LOG_DEBUG("Entity::~Entity(%" PRId32 ")", m_id);
}
