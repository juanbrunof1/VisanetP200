/*
 * IdleScreen.cpp
 *
 *  Created on: 19 oct. 2017
 *      Author: RaudiS1
 */

#include "IdleScreen.h"
#include <syslog.h>
#include <log/liblog.h>
#include <log/logapi_stream.hpp>
#include <log/syslogcmd.h>
#include "Thread/Thread.h"
#include "TransactionData.h"
#include "UI/IdleImageView.h"
#include "UI/IdleVideoView.h"
#include "Utils/SysInfo.h"

#include "Utils/Info.h"

#include <sysinfo/sysbeep.h>
#include <sysinfo/sysinfo.h>

IdleScreen::IdleScreen() {
}


IdleScreen::~IdleScreen() {
	// TODO Auto-generated destructor stub
}


void IdleScreen::start(){

	//#ifdef _P200
		IdleImageView view;
	//#elif _MX925
	//	IdleVideoView view;
	//#endif

	int result;
	bool firstRun = true; //true;
	bool showAgain = false;
	TransactionData * td = ((TransactionData *)VSApplication::instance()->getTransactionData());

	for(;;){


		LOGF_TRACE("MEMORY AND CPU USAGE BEGIN	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
		LOGF_TRACE("Total Virtual Memory :	%lld", SysInfo::getTotalVirtualMem());
		LOGF_TRACE("Total Physical Memory: 	%lld", SysInfo::getTotalPhysicalMem());
		LOGF_TRACE("Virtual Memory Used  :	%lld", SysInfo::getVirtualMemUsed());
		LOGF_TRACE("Physical Memory Used :	%lld", SysInfo::getPhysicalMemUsed());
		LOGF_TRACE("CPU % 				 :	%5.1f", SysInfo::getCPUPercentUsed());
		LOGF_TRACE("MEMORY AND CPU USAGE END	<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<");

		MinMsgQueue<int> queue;

		LOGF_TRACE("THREAD BEGIN	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
		pthread_mutex_lock(&Thread::mutex_idle);
		if(firstRun){
			pthread_cond_wait( &Thread::condition_idle, &Thread::mutex_idle);
			firstRun = false;
		}
		pthread_mutex_unlock(&Thread::mutex_idle);

		LOGF_TRACE("SHOW 		>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");

        int ret_val = -1;  // PGC BACKLIGHT 10Nov21
		ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
		LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
		ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
		LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
		

		view.showAsync(queue);
		td->idleScreenID = view.trxID;
		LOGF_TRACE("RECEIVE 	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
		queue.receive(result);
		LOGF_TRACE("ABORT 	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
		view.abort();

		//pthread_cond_signal(&Thread::condition_idle);


		switch (result) {
			case 13:
				break;
			case 753:
				firstRun = true;
				td->commandType = CMD_EDIT_CONFIG;
				//pthread_cond_signal( &Thread::condition_var);
				break;
			case 756: //
				firstRun = true;
				td->commandType = CMD_EDIT_BINES;
				//pthread_cond_signal( &Thread::condition_var);
				break;
			default:
				firstRun = true;
				break;
		}

		/*
		pthread_mutex_lock(&Thread::mutex_idle);
		pthread_cond_wait( &Thread::condition_idle, &Thread::mutex_idle);
		pthread_mutex_unlock(&Thread::mutex_idle);
		*/
		vfisysinfo::sysBeepNormal(VSApplication::instance()->getBeepVolume());


		LOGF_TRACE("RESULT 	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> %d", result);

		LOGF_TRACE("THREAD END	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
	}
}


void IdleScreen::stop(){

	LOGF_TRACE("STOP IDLE!!!!!!!");
}
