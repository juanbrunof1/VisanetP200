// related header --------------------------------------------------------------------------------------
#include "Timer.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <string>
#include <string.h>
#include <unistd.h>

// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
#include <evt/libevt.h>

// project headers -------------------------------------------------------------------------------------
#include "../Application/Events.h"
#include "../Application/Error.h"
#include "../Utils/utils.h"

using namespace core;


Timer::Timer ()
{
	TimerEvents.clear();
	TimerWaiters.clear();
}


void Timer::setTimer(int idTimer, unsigned int timeout) 
{
	std::map<int,Event>::iterator it;
	std::map<int,WaiterHandle>::iterator it2;
	LOGF_TRACE("setTimer");
	LOGF_TRACE("idTimer [%d]  timeout[%d]",idTimer ,timeout);

	it = TimerEvents.find(idTimer);
	if (it != TimerEvents.end())
	{
		evt_stop_timer(this->TimerEvents[idTimer].handle);
		TimerEvents.erase (it);
	}

	it2= TimerWaiters.find(idTimer);
	if (it2!= TimerWaiters.end())
	{
		evt_destroy_waiter(TimerWaiters[idTimer]);
		TimerWaiters.erase (it2);
	}
		
	
	TimerEvents[idTimer].id = evt_make_uid_os(1, OS_EVT_TIMER);
	TimerEvents[idTimer].handle = evt_start_timer(timeout);
	
	TimerWaiters[idTimer] = evt_init_waiter(&TimerEvents[idTimer], 1);
	
}

bool Timer::checkTimer(int idTimer , bool clear) 
{
	//LOGF_TRACE("checkTimerOut");
	//LOGF_TRACE("idTimer [%d]",idTimer);

	if (TimerEvents.find(idTimer) == TimerEvents.end())
		return false;

	if (TimerWaiters.find(idTimer) == TimerWaiters.end())
		return false;

	if(evt_peek_by_handle(this->TimerWaiters[idTimer], &this->TimerEvents[idTimer], 1)>0) 
	{
		evt_get_by_handle(this->TimerWaiters[idTimer], &this->TimerEvents[idTimer], 1);
		evt_stop_timer(this->TimerEvents[idTimer].handle);

		if(clear)
		{
			LOGF_TRACE("clear...");
			TimerEvents.erase(idTimer);
			TimerWaiters.erase(idTimer);
		}
		LOGF_TRACE("idTimer [%d]  TimeOut!!!!",idTimer);
		return true;
	}
	
	return false;
}

void Timer::clearTimer(int idTimer) 
{
	//LOGF_TRACE("clearTimer");
	//LOGF_TRACE("idTimer [%d]",idTimer);

	if (TimerEvents.find(idTimer) == TimerEvents.end())
		return;

	if (TimerWaiters.find(idTimer) == TimerWaiters.end())
		return;

	LOGF_TRACE("clear...");
	TimerEvents.erase(idTimer);
	TimerWaiters.erase(idTimer);
	
	return ;
}



int Timer::checkTimers ( ) 
{
	int idTimer = -1;
	
	//LOGF_TRACE("checkTimers");

	for (std::map<int,Event> ::iterator it=TimerEvents.begin(); it!=TimerEvents.end(); ++it)
	{
		if (checkTimer(it->first))
		{
			idTimer = it->first;
			break;
		}
	}

	if(idTimer > 0)
	{
		LOGF_TRACE("clear...");
		TimerEvents.erase(idTimer);
		TimerWaiters.erase(idTimer);
	}

	//LOGF_TRACE("idTimer [%d]",idTimer);
	return idTimer;
}


bool Timer::existTimer (int idTimer)
{
	LOGF_TRACE("existTimer");

	if (TimerEvents.find(idTimer) == TimerEvents.end())
	{
		LOGF_TRACE("existTimer");
		return false;
	}

	return true;
}




