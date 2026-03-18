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

//#include "../logger.hpp"
#include <util/vcmp.hpp>
#include <util/math.hpp>
#include <stddef.h>

extern PluginFuncs* vcmpFunctions;

class Player;
class Vehicle;
class Pickup;
class Stream; // I don't want to get any messier so I'll just leave this here "for now"

class Entity
{
public:
	const int32_t m_id;
protected:
	Vector3       m_position;

	Entity(int32_t entityId);
	virtual ~Entity();

	virtual void           SetOption(int option, bool toggle)   const = 0;
	virtual void           SetHealth(float health)              const = 0;
	virtual void           SetImmunityFlags(uint32_t flags)     const = 0;
	virtual void           SetPosition(const Vector3& position) const = 0;
	virtual bool           GetOption(int option)                const = 0;
	virtual int32_t        GetWorld()                           const = 0;
	virtual int32_t        GetModel()                           const = 0;
	virtual float          GetHealth()                          const = 0;
	virtual const Vector3& GetPosition()                              = 0;
};

// -----------------------------------------------------------------------------

#define ENTITY_SUCCESS     0
#define ENTITY_INVALID_ID  1
#define ENTITY_SLOT_IN_USE 2

/*
	T = Entity type
	N = Max. entity count
*/
template<typename T, size_t N>
class EntityManager
{
private:
	static bool IsEntityIdValid(int32_t entityId);

protected:
	T* m_entities[N];

	EntityManager();
	~EntityManager();

public:
	int  New(T** entity, int32_t entityId);
	void Delete(T* entity);
	T*   Get(int32_t entityId) const;
};

template<typename T, size_t N>
inline bool EntityManager<T, N>::IsEntityIdValid(int32_t entityId)
{
	return (entityId >= 0) && (entityId <= (N - 1));
}

template<typename T, size_t N>
EntityManager<T, N>::EntityManager() : m_entities()
{
	//LOG_DEBUG("EntityManager<T, %zu>::EntityManager()", N);
}

template<typename T, size_t N>
EntityManager<T, N>::~EntityManager()
{
	//LOG_DEBUG("EntityManager<T, %zu>::~EntityManager()", N);

	// Delete any entities that may be active
	for (T* entity : m_entities) { if (entity) { Delete(entity); } }
}

template<typename T, size_t N>
int EntityManager<T, N>::New(T** entity, int32_t entityId)
{
	if (!IsEntityIdValid(entityId)) { return ENTITY_INVALID_ID; }
	if (m_entities[entityId]) { return ENTITY_SLOT_IN_USE; }

	m_entities[entityId] = new T(entityId);
	if (entity) { *entity = m_entities[entityId]; }
	return ENTITY_SUCCESS;
}

template<typename T, size_t N>
void EntityManager<T, N>::Delete(T* entity)
{
	int32_t entityId = entity->m_id;
	delete entity;
	m_entities[entityId] = nullptr;
}

template<typename T, size_t N>
inline T* EntityManager<T, N>::Get(int32_t entityId) const
{
	return IsEntityIdValid(entityId) ? m_entities[entityId] : nullptr;
}
