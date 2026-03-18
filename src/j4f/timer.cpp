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

#include "timer.hpp"
#include "logger.hpp"
#include "assert.hpp"
#include <util/common.hpp>
#include <stdarg.h>
#include <util/string.hpp>

Timer::Timer()
{
	LOG_DEBUG("Timer::Timer()");
}

Timer::~Timer()
{
	LOG_DEBUG("Timer::~Timer()");
}

#ifdef DEBUG_BUILD
void Timer::AssertGetData(int index, char expectedType) const
{
	ASSERT((m_dataCount > 0), "Timer has no data.");
	ASSERT((index >= 0) && (index < m_dataCount), "Index '%d' to retrieve timer data from "
		"is out of the permitted 0-%d boundaries.", index, (m_dataCount - 1));
	ASSERT((m_dataMask[index] == expectedType), "Timer data at index %d is of type '%c', "
		"but a type of '%c' was expected.", index, m_dataMask[index], expectedType);
}
#else
#define AssertGetData(index, expectedType) ((void)0)
#endif

int Timer::GetInt(int index) const
{
	AssertGetData(index, 'i');
	return *(int*)m_data[index];
}

float Timer::GetFloat(int index) const
{
	AssertGetData(index, 'f');
	return *(float*)m_data[index];
}

char* Timer::GetString(int index) const
{
	AssertGetData(index, 's');
	return (char*)m_data[index];
}

// -----------------------------------------------------------------------------

TimerManager::TimerManager() : m_timers()
{
	LOG_DEBUG("TimerManager::TimerManager()");
}

TimerManager::~TimerManager()
{
	LOG_DEBUG("TimerManager::~TimerManager()");

	// Delete any timers that may still be running
	for (Timer* timer : m_timers) { if (timer) { Delete(timer); } }
}

int TimerManager::New(Timer** timer, TimerCallback callback, float interval, const char* dataMask, ...)
{
	// Attempt to find a free slot at which to store our new timer
	int timerId = (int)FindZeroInArray(m_timers, MAX_TIMERS);
	if (timerId == -1) { return TIMER_NO_AVAILABLE_SLOT; }

	Timer* newTimer = new Timer;
	newTimer->m_calledTimes = 0;
	newTimer->m_totalTicks  = 0.0;
	newTimer->m_callback    = callback;
	newTimer->m_interval    = interval;
	newTimer->m_id          = timerId;
	newTimer->m_dataCount   = 0;
	if (dataMask && *dataMask)
	{
		// Interpret the data we were given accordingly
		void* data;
		va_list ap;
		va_start(ap, dataMask);
		do
		{
			ASSERT((newTimer->m_dataCount < MAX_TIMER_DATA), "Timer cannot hold any more data.");
			switch (*dataMask)
			{
			case 'i': // 'i'nteger
				data = new int(va_arg(ap, int));
				break;

			case 'f': // 'f'loat
				data = new float((float)va_arg(ap, double));
				break;

			case 's': // 's'tring
				data = StrDup(va_arg(ap, char*));
				break;

			#ifdef DEBUG_BUILD
			default:
				ABORT("Invalid timer data type '%c'.", *dataMask);
			#endif
			}

			// Store data into timer
			newTimer->m_data[newTimer->m_dataCount] = data;
			newTimer->m_dataMask[newTimer->m_dataCount] = *dataMask;
			++newTimer->m_dataCount;
		}
		while (*++dataMask);
		va_end(ap);
	}

	m_timers[timerId] = newTimer;
	if (timer) { *timer = newTimer; }
	return TIMER_SUCCESS;
}

void TimerManager::Delete(Timer* timer)
{
	int i;
	for (i = 0; i < timer->m_dataCount; ++i)
	{
		switch (timer->m_dataMask[i])
		{
		case 'i': // 'i'nteger
			delete (int*)timer->m_data[i];
			break;

		case 'f': // 'f'loat
			delete (float*)timer->m_data[i];
			break;

		case 's': // 's'tring
			delete[] (char*)timer->m_data[i];
			break;
		}
	}

	i = timer->m_id;
	delete timer;
	m_timers[i] = nullptr;
}

void TimerManager::Process(float ticks)
{
	for (Timer* timer : m_timers)
	{
		// Must we invoke its callback now?
		if (timer && ((timer->m_totalTicks += ticks) >= timer->m_interval))
		{
			timer->m_totalTicks = 0.0;
			++timer->m_calledTimes;
			// Ready to be killed off?
			if (timer->m_callback(timer)) { Delete(timer); }
		}
	}
}
