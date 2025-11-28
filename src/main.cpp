/*! \mainpage CORVET Reference Application
 *
 * \section introduction Introduction
 *
 * This application intends to help develpers understand how to build applications based on CORVET, LAC's framework based on ADK components. \n
 * It provides the most common workflows found in a typical ISO8583 financial application, such as Sale, Refund, Void and Settlement. \n
 *
 *
 * \section prerequisites Pre-requisites
 * The following software is required to build the latest version of this application. \n
 * - Windows \n
 * - GnuWin32 (installed in "C:\Program Files (x86)\GnuWin32") \n
 * - ADK 4.2.0 (installed in "C:\toolchains\adk-full-ext-4.2.0-138") \n
 * - Latest SDKs for eVo, VOS and VOS2 (installed under "C:\toolchains\...") \n
 * - Latest toolchains for eVo, VOS and VOS2 (installed under "C:\toolchains\...") \n
 * - Latest CORVET core library (core.a) \n
 *
 * \section architecturaloverview Architectural overview
 * This application consists, basically, in a set of menues, workflows and tasks. Worklows in turn are described as a set of tasks. Finally tasks
 * could be seen as an atomic function or step inside the workflow. \n
 * The developer is then responsible for describing these workflows as groups of tasks and associate each of them to a menu item or an event. \n
 * It's the Application object (core) who's responsible for executing the workflows accordingly.
 *
 * \section building Building
 * build.bat <platform> DEBUG CLEAN PACKFULL
 *
 * \section projectorganization Project organization
 * The project and any other project based on it must follow the following structure:
 * -
 */


// precompiled header
#include "pch.h"
// related header --------------------------------------------------------------------------------------
#include "main.h"
// project headers -------------------------------------------------------------------------------------
#include "DBHelpers.h"
#include "TransactionData.h"
#include "WorkflowFactory.h"
#include <syslog.h>
#include <log/liblog.h>
#include <log/logapi_stream.hpp>
#include <log/syslogcmd.h>
#include "Thread/Thread.h"
#include "WorkFlowManager.h"
#include "VSApplication.h"
#include "IdleScreen.h"
#include <signal.h>
//jbf tempo #include <svcmgr/svc_mplayer.h>
#include <svcmgr/svc_mplayer.h>
#include "UI/SplashView.h"
#include "versionApp.h"
//jbf tempo #include <svcmgr/svc_sound.h>}
#include <svcmgr/svc_sound.h>
#include "Utils/OpenDir.h"

//jbf tempo #include <svc.h>  // pgc 21may21
#include <svc.h>  // pgc 21may21

#ifdef _VRXEVO
static void verix_init() {
	#ifdef FREE_TYPE_NO_VALIDATE
	if((_SYS_VERSION>=0x301)  &&(_syslib_version()>=0x301)) {
	  setFree(FREE_TYPE_NO_VALIDATE);
	}
	#endif
#endif


using namespace vfigui;

/**
 * @brief Function Call When Entry SysMode
 * @author RaudiS1@verifone.com
 * @param signal Unused
 * @date 12/07/17
 * */
static void makeAtExitCalled(int signal){
	//pgc 22May21 #ifdef _MX925
           mplayer_stopall();
		   // jbf tempo mplayer_stopall();
	//pgc 22May21 #endif
    exit(0);
}



//#include <syslog.h>
//#include <log/liblog.h>
//#include <log/logapi_stream.hpp>
//#include <log/syslogcmd.h>
//#include "Thread/Thread.h"
//#include "TransactionData.h"
//#include "UI/IdleImageView.h"
//#include "UI/IdleVideoView.h"
//#include "Utils/SysInfo.h"
//
//int main(){
//
//	signal(SIGTERM, makeAtExitCalled);
//
//	LOGAPI_INIT("App");
//	LOGAPI_SETOUTPUT(LOGAPI_ALL);
//	LOGAPI_SETLEVEL(LOGAPI_TRACE);
//	LOGAPI_SET_VERBOSITY(LOGAPI_VERB_FILE_LINE);
//
//
//	IdleScreen* myIdleScreen = new IdleScreen();
//
//	pthread_mutex_init(&Thread::mutex,0);
//
//	Thread idleScreeThread(myIdleScreen);
//
//	idleScreeThread.start();
//
//	idleScreeThread.join();
//
//	pthread_mutex_destroy(&Thread::mutex);
//
////	IdleVideoView view;
////	for(;;){
////			LOGF_TRACE("INICIO >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
////			MinMsgQueue<int> queue;
////			int result;
////			view.showAsync(queue);
////			queue.receive(result);
////			view.abort();
////			LOGF_TRACE("RESULT 	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> %d", result);
////			LOGF_TRACE("ESPERANDO >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
////			sleep(1);
////			LOGF_TRACE("1 Segundo >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
////			sleep(2);
////			LOGF_TRACE("2 Segundo >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
////			LOGF_TRACE("FIN >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
////		}
//
//}



int main() {

#ifdef _VRXEVO
	verix_init();
#endif
#if 1
	LOGAPI_SET_VERBOSITY(LOGAPI_VERB_FILE_LINE | LOGAPI_VERB_PID);	// In ADK 4.4.X, this line should be before INIT
	LOGAPI_INIT("visanet");
	LOGAPI_SETOUTPUT(LOGAPI_ALL);
	LOGAPI_SETLEVEL(LOGAPI_TRACE);
	LOGF_TRACE("--main-- LOGAPI_INIT");
#endif

	SplashView splashView;
	LOGF_TRACE("--main-- myadkapp");
    VSApplication::instance()->setName("myadkapp");

    WorkFlowManager* myWorkFlowManager = new WorkFlowManager();
    IdleScreen* myIdleScreen = new IdleScreen();
    LOGF_TRACE("--main--");
    std::string password;
    core::Table* table=NULL;
	std::string mainMenuTitle = "WELCOME!";
	std::string workflowName;
	bool showSB=false;
	LOGF_TRACE("--main--");
	signal(SIGTERM, makeAtExitCalled);
#if test_leak_evo
	vfihtml::stringmap values;
	char temp[10+1];
	JSObject jsobj;

	for(int i=1;i<10;i++) {
		sprintf(temp, "%d", i);
		jsobj[i-1]("num_key")=temp;
		jsobj[i-1]("retcode")=temp;
		sprintf(temp, "item %d", i);
		jsobj[i-1]("text")=temp;
	}

	values["select_items"] = jsobj.dump();


	while(1) {
		vfigui::uiInvokeURLAsync(values, "MenuView.html", NULL, NULL);
	}

#endif

	LOGF_TRACE("--main--");
	uiSetPropertyInt(UI_PROP_PASSWORD_CHAR,'#');
	uiSetPropertyInt(UI_PROP_PASSWORD_SHOW_CHAR,0);
	uiSetPropertyInt(UI_PROP_STATISTICS, 1);

#if 0
    sleep(3);

	syslcmd_set_cfg_str(UDP_HOST, "10.24.15.49");
	syslcmd_set_cfg_int(UDP_PORT, 514);
	syslcmd_set_cfg_int(DESTINATION, 1);
	syslcmd_set_cfg_int(LOG_LEVEL, 7);
	syslcmd_set_cfg_int(ENABLED, 1);
	syslcmd_apply_config();
#endif
	LOGF_TRACE("--main-- onCreate");
    if(VSApplication::instance()->onCreate(false)==core::Application::FAILURE) return -1;
    LOGF_TRACE("--main-- onCreate");
    if(VSApplication::instance()->onStart(showSB)==core::Application::FAILURE) return -1;
    LOGF_TRACE("--main--");
	int enabled=0;
#if 0
	syslcmd_set_cfg_int(ENABLED, 0);
	LOGAPI_SETLEVEL(LOGAPI_OFF);
	syslcmd_apply_config();
#endif
	syslcmd_get_cfg_int(ENABLED, &enabled);

#if 0

	int x;
	const char *szValue = getenv("log");

	if(!szValue) {
		putenv("log=1");
		syslcmd_set_cfg_str(UDP_HOST, "192.168.0.7");
		syslcmd_set_cfg_int(UDP_PORT, 514);
		syslcmd_set_cfg_int(DESTINATION, 1);
		syslcmd_set_cfg_int(LOG_LEVEL, 7);
		syslcmd_set_cfg_int(ENABLED, 1);
		syslcmd_apply_config();
		core::utils::sysRestart();

	}
#endif

#if 0
	//if(enabled==0) {
		syslcmd_set_cfg_str(UDP_HOST, "192.168.1.103");
		syslcmd_set_cfg_int(UDP_PORT, 514);
		syslcmd_set_cfg_int(DESTINATION, 1);
		syslcmd_set_cfg_int(LOG_LEVEL, 7);
		syslcmd_set_cfg_int(ENABLED, 1);
		syslcmd_apply_config();
		core::utils::sysRestart();
	//}
#endif

#if 0
	syslcmd_set_cfg_int(DESTINATION, 2);
	syslcmd_set_cfg_int(SERIAL_COM, 1);
	syslcmd_set_cfg_int(LOG_LEVEL, 7);
	syslcmd_set_cfg_int(ENABLED, 1);
	syslcmd_apply_config();
#endif
	//LOGF_TRACE("IdleImageFullScreenView.html");
	//vfihtml::stringmap values;
	//vfigui::uiInvokeURL(values, "IdleImageFullScreenView.html");
	//LOGF_TRACE("IdleImageFullScreenView.html");

    char temp[20+1];
    sprintf(temp, "%s", getVersionApp());
    splashView.setBodyTitle(temp);
    splashView.setProgress(100);
    splashView.show();
    sleep(1);


#ifdef _VRXEVO
    if(VSApplication::instance()->setParamsDB("master.db")!=core::Application::SUCCESS) {
#else
	if(VSApplication::instance()->setParamsDB("flash/master.db")!=core::Application::SUCCESS) {
#endif
		LOGF_TRACE("ERROR ABRIENDO MASTER.DB");
		return -1;
	}
	OpenDir::copy_file("/home/usr1/flash/Slider/idle1.gif", "/home/usr1/flash/Slider/idle.gif");


	VSApplication::instance()->getDictionary()->setActiveLanguage("spanish");
       //jbf tempo sound_volume(90);
           sound_volume(90);	   




//	syslcmd_set_cfg_int(ENABLED, 0);
//	LOGAPI_SETLEVEL(LOGAPI_OFF);
//	uiSetLogMask(0);
//	syslcmd_apply_config();
	// BEGIN|


#if TEST_JP
	int i=0;
	//System::setDeviceVolume(100);
	mplayer_videoDoubleBuffer(0); // Disable Double Buffer
	uiInvokeURLAsync(NULL, "IdleVideoView.html", NULL, NULL);

	while(1) {
		vfisysinfo::sysBeepNormal(100);
		sleep(1);
		i++;
		LOGF_TRACE("LOOP = %d", i);
	}

#endif
	pthread_mutex_init(&Thread::mutex,0);


	VSApplication::instance()->setTransactionData((void*)(new TransactionData()));


	Thread ecrAgentThread(VSApplication::instance());
	Thread workFlowThread(myWorkFlowManager);
	Thread idleScreeThread(myIdleScreen);

	//ecrAgentThread.start();
	workFlowThread.start();
	idleScreeThread.start();

	//ecrAgentThread.join();
	workFlowThread.join();
	idleScreeThread.join();

	pthread_mutex_destroy(&Thread::mutex);
	// END

	if(VSApplication::instance()->onStop()==core::Application::FAILURE){
		LOGF_TRACE("MY APP STOOOOOOOOOOOOOOOPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP!!!!");
		return -1;
	}
	if(VSApplication::instance()->onDestroy()==core::Application::FAILURE){
		LOGF_TRACE("MY APP DESTROYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYYY!!!!");
		return -1;
	}


    LOGF_TRACE("MY APP ENDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDD!!!!");
    return 0;
}


