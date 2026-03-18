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

#define MAX_TIMER_DATA 4

// Return value of a callback tells the timer manager whether the lifetime of a timer
// should be immediately terminated (true) or not (false). In the case it should, the manager
// cleans up resources used by the timer, and signals that the slot that was being used for it
// is now available for use again. Otherwise, the timer will continue to execute endlessly
// until the callback happens to return true, or the server shuts down
typedef bool (*TimerCallback)(class Timer*);

class Timer
{
	friend class TimerManager;

public:
	long long     m_calledTimes;
private:
	double        m_totalTicks;
	TimerCallback m_callback;
	void*         m_data[MAX_TIMER_DATA];
public:
	float         m_interval;
private:
	int           m_id;
	int           m_dataCount;
	char          m_dataMask[MAX_TIMER_DATA];

	Timer();
	~Timer();

#ifdef DEBUG_BUILD
	void AssertGetData(int index, char expectedType) const;
#endif
public:
	int   GetInt(int index) const;
	float GetFloat(int index) const;
	char* GetString(int index) const;
};

// -----------------------------------------------------------------------------

#define MAX_TIMERS 128

#define TIMER_SUCCESS           0
#define TIMER_NO_AVAILABLE_SLOT 1

extern class TimerManager
{
private:
	Timer* m_timers[MAX_TIMERS];

public:
	TimerManager();
	~TimerManager();

	int  New(Timer** timer, TimerCallback callback, float interval, const char* dataMask = nullptr, ...);
	void Delete(Timer* timer);
	void Process(float ticks);
} *timerManager;
