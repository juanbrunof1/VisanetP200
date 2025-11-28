#ifndef CORE_TIMER_H_INCLUDED
#define CORE_TIMER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <vector>
#include <string>
#include <map>

// other libs headers ----------------------------------------------------------------------------------
#include <evt/libevt.h>
// project headers -------------------------------------------------------------------------------------

namespace core {


class Timer 
{
	public:
		typedef enum  	{	SUCCESS=0,
							FAILURE=1,
							TIMEOUT=2}  TIMER_RESULT;

		

		Timer ();

		
		void setTimer(int id, unsigned int timeout); 
		bool checkTimer(int idTimer , bool clear=false); 
		void clearTimer(int idTimer); 
		int  checkTimers ( ); 
		bool existTimer (int idTimer);	
		
	private:

		 std::map<int,Event> TimerEvents;
		 std::map<int,WaiterHandle> TimerWaiters;


};

}

#endif
