// related header --------------------------------------------------------------------------------------
#include "Application.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <string>
#include <string.h>
#include <unistd.h>
// other libs headers ----------------------------------------------------------------------------------
#include <evt/libevt.h>
#include <html/gui.h>
#include <log/liblog.h>
#include <log/syslogcmd.h>
#include <msr/msr.h>
#include <sysinfo/sysbar.h>
#include <sysinfo/sysbeep.h>
#include <sysinfo/sysinfo.h>
#include <tec/tec.h>
//JRS 25/01/2017
#include <com/libcom.h>
#include "ipc/ipc.h"
#include "ipc/notify.h"
#include "pthread.h"
// project headers -------------------------------------------------------------------------------------
#include "../Comms/CommWrapper.h"
#include "context.h"
#include "../VHQ/VHQInterface.h"
#include "dictionary.h"
#include "../EMV/EMVManager.h"
#include "events.h"
#include "error.h"
#include "../Memory/HeapManagement.h"
#include "../Print/PrinterManager.h"
#include "../Security/SecurityManager.h"
#include "task.h"
#include "../UI/AlertView.h"
#include "../UI/ScrollListView.h"
#include "../UI/SplashView.h"
#include "../Utils/utils.h"
#include "../version.h"
extern "C"{
	#include <buzzer.h>
}
using namespace core;
using namespace vfigui;

/**
 *
 * @param appName : Application's logical name. Used by logger.
 */
Application::Application(std::string appName) {
	this->name = appName;
	this->currentParentMenu = NULL;
	this->ipcServer = NULL;
	signal_level = 0;
	inGprsTech = 0;
	boGraphMode = false;
	boVHQNotify = false;
	vhq_evt_notify.clear();
	WF_ID_OK_KEY = 0;
	buzzerVolume = 50;
	
	// jbf 20200618
	//timeReboot = 0;
	//localTimeReboot = 0;
	//szLocalTimeReboot = "000000";
	
	emvADKDspResult= (-99);
}


void Application::setBuzzerVolume(int volume){
	this->buzzerVolume = volume;
}


Application::~Application() {

}


/**
 *
 * @param initLog :Turn on logs.
 * @return
 */
Application::APP_RESULT Application::onCreate(bool initLog) {

	if (initLog)
		this->initializeLog();
	LOGF_TRACE("Application::onCreate()");

	evt_init(SIDE_BOTH, 1, 10);

	memset(&this->mainMenuEvent, 0, sizeof(Event));
	this->mainMenuEvent.id = evt_make_uid(1, EVT_GUI);
	this->mainMenuWaiter = evt_init_waiter(&this->mainMenuEvent, 1);

	if (boVHQNotify) {
		memset(&this->vhqEvent, 0, sizeof(Event));
		this->vhqEvent.id = evt_make_uid(1, EVT_VHQ);
		this->vhqWaiter = evt_init_waiter(&this->vhqEvent, 1);
	}

	memset(&this->ipcEvent, 0, sizeof(Event));
	this->ipcEvent.id = evt_make_uid(1, EVT_IPC_IN);
	this->ipcWaiter = evt_init_waiter(&this->ipcEvent, 1);

	this->curLayout = "layout";

	return SUCCESS;
}

/**
 *
 * @param showSB
 * @return
 */
Application::APP_RESULT Application::onStart(bool showSB) {
	SplashView splashView;
	unsigned int progress = 0;
	unsigned int progressDelta = 100 / 7;
	int result;
	LOGF_TRACE("--onStart-- showSB[%d]",showSB);
	uiReadConfig();
	uiSetPropertyString(UI_PROP_CSS, "style.css");

	this->showSB = showSB;
	if (showSB)
		this->curLayout = "layout-with-status";
	else
		this->curLayout = "layout";

	//if (this->showSB)
	//	this->startStatusBar();

	//// IPC initialization --------------------------------------------------------------------
	//LOGF_TRACE("--onStart-- Initializing IPC...");
	//splashView.setBodyTitle("Initializing IPC...");
	//splashView.show();

	//this->run_ipcServer();
	////iPS_DeleteKeys(DEL_ALL);
	/*! Define critical section ASAP to avoid going into a IPC state */
	//progress += progressDelta;
	//splashView.setProgress(progress);
	//splashView.show();
	//sleep(1);

	// COMMS initialization --------------------------------------------------------------------
	LOGF_TRACE("--onStart-- Initializing COMMS...");
	splashView.setBodyTitle("Initializing COMMS...");
	splashView.show();

	if (commWrapper.init() != CommWrapper::SUCCESS)
	//{
		//splashView.setBodyTitle("Initializing ERROR...");
		//splashView.show();
		return FAILURE;
    //}		
	progress += progressDelta;
	splashView.setProgress(progress);
	splashView.show();
	sleep(1);	

	// SEC initialization ----------------------------------------------------------------------
	LOGF_TRACE("--onStart-- Initializing SEC...");
	splashView.setBodyTitle("Initializing SEC...");
	splashView.show();
	result = secManager.initialize();
	LOGF_TRACE("--onStart-- initialize[%d]", result);
	if (result != SecurityManager::SUCCESS)
	{
		//splashView.setBodyTitle("Initializing ERROR SEC");
		//splashView.show();		
		return FAILURE;
		//sleep(5);
	}

	progress += progressDelta;
	splashView.setProgress(progress);

	splashView.show();
	sleep(1);
	LOGF_TRACE("--onStart--");

	// Dictionary initialization ---------------------------------------------------------------
	LOGF_TRACE("--onStart-- Initializing DICT...");
	splashView.setBodyTitle("Initializing DICT...");
	splashView.show();
	this->dictionary = new Dictionary();
	if (!this->dictionary)
		return FAILURE;

#ifdef _VRXEVO
	if(this->dictionary->open("dictionary.db")!=Dictionary::SUCCESS) return FAILURE;
#else
	if (this->dictionary->open("flash/dictionary.db") != Dictionary::SUCCESS)
	{
		return FAILURE;
	}
#endif
	LOGF_TRACE("--onStart--");

	//this->dictionary->setActiveLanguage("english");
	progress += progressDelta;
	splashView.setProgress(progress);
	splashView.show();
	sleep(1);


	// EMV initialization ----------------------------------------------------------------------
	LOGF_TRACE("--onStart-- Initializing EMV...");
	splashView.setBodyTitle("Initializing EMV...");
	splashView.show();
	result = emvManager.init(&secManager);
	LOGF_TRACE("emvManager.init() = %d", result);
	if (result != EMVManager::SUCCESS)
		return FAILURE;
	progress += progressDelta;
	splashView.setProgress(progress);
	splashView.show();
	sleep(1);

	if (core::utils::isCtlsCapable())
	{
		// EMV Ctls initialization -----------------------------------------------------------------
		LOGF_TRACE("--onStart-- Initializing CTLS...");
		splashView.setBodyTitle("Initializing CTLS...");
		splashView.show();
		if (emvCtlsManager.init(&secManager, this->curLayout, "layout-led") != EMVCtlsManager::SUCCESS)
			return FAILURE;
	}
	progress += progressDelta;
	splashView.setProgress(progress);
	splashView.show();
	sleep(1);

	// VHQ initialization -----------------------------------------------------------------
	if (boVHQNotify)		//Daee 25/01/2017
	{
		LOGF_TRACE("--onStart-- Initializing VHQ...");
		splashView.setBodyTitle("Initializing VHQ...");
		splashView.show();
		vhq->registerApp( this->name );			//Daee 09/02/2017  /*this just Agent resgister*/
		//if(vhq->registerApp( this->name )!= SUCCESS) return FAILURE;
		progress+=progressDelta;
		splashView.setProgress(progress);
		splashView.show();
		sleep(1);
	} else {
		progress += progressDelta;
		splashView.setProgress(progress);
	}

	// Context initialization ------------------------------------------------------------------
	LOGF_TRACE("--onStart-- Context");
	this->context = new Context();
	if (this->context->initialize() != Context::SUCCESS)
		return FAILURE;
	this->context->setCommManager(&this->commWrapper);
	this->context->setEmvManager(&this->emvManager);
	this->context->setDictionary(this->dictionary);
	this->context->setSecManager(&this->secManager);
	this->context->setVhqInterface(this->vhq = new VHQIf);
	this->context->setCCPManager(&this->ccpManager);
	this->context->setTimerManager(&this->timers);
	this->printerManager.setDisplayError_CB(&this->printerErrorCallback, this);
	this->context->setPrinterManager(&this->printerManager);
	this->emvCtlsManager.setDisplayText_CB(&this->emvADKTextDisplayCallback,this);
	this->context->setEmvCtlsManager(&this->emvCtlsManager);
	this->context->emvADKDspResult = &this->emvADKDspResult;
	LOGF_TRACE("--onStart-- ");
	progress += progressDelta;
	splashView.setProgress(progress);
	splashView.show();
	sleep(1);

	// Display Core version --------------------------------------------------------------------
	char temp[20 + 1];
	sprintf(temp, "CORE: %s", getVersion());
	splashView.setBodyTitle(temp);
	splashView.show();
	sleep(1);
	LOGF_TRACE("--onStart-- [%s]", temp);
	if (this->showSB)
		this->startStatusBar();

	this->initMSR();

	boGraphMode = false;
	//boGraphMode = true;
	LOGF_TRACE("--onStart-- END");
	return SUCCESS;
}

//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
void *Application::run_ipc(void * data)
{
    int status = vfiipc::ipcNotificationServer();

    if ( vfiipc::NOTIFY_OK != status )
    {
        printf("Can't start notification server:%d\n", status );
    }

    return NULL;
}

int Application::run_ipcServer( void )
{
    int status = 0;
    pthread_t accept_connection_thread;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&attr,8*1024); // use 8 KB as default stack size for session threads

    if (!pthread_create(&accept_connection_thread,&attr,run_ipc,NULL))
    {
        printf("IPC thread started\n");
    }
    else
    {
        printf("Could not start IPC thread\n");
    }
    pthread_attr_destroy(&attr);
    printf("Init IPC server\n");
    return status;
}
//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5

Application::APP_RESULT Application::startIPCServer(std::string pipeName) {

	if (this->ipcServer)
		this->stopIPCServer();

	this->ipcServer = new IPCServer();
	if (!this->ipcServer)
		return FAILURE;

	if (this->ipcServer->initialize(pipeName) != IPCServer::SUCCESS) {
		this->ipcServer->close();
		delete this->ipcServer;
		this->ipcServer = NULL;
		return FAILURE;
	}
	return SUCCESS;
}

Application::APP_RESULT Application::stopIPCServer() {
	if (this->ipcServer)
		this->ipcServer->close();
	delete this->ipcServer;
	this->ipcServer = NULL;
	return SUCCESS;
}

IPCServer* Application::getIPCServer() {
	return this->ipcServer;
}


Application::APP_RESULT Application::setParamsDB(std::string fileName) {
	return (APP_RESULT) this->context->setParamsDB(fileName);

}


Database* Application::getParamsDB() {
	return this->context->getParamsDB();
}


int Application::loop() {
	int idTimer;

	if (evt_peek_by_handle(this->mainMenuWaiter, &this->mainMenuEvent, 1) > 0) {
		evt_get_by_handle(this->mainMenuWaiter, &this->mainMenuEvent, 1);
		int selection;
		memcpy(&selection, this->mainMenuEvent.raised_data, sizeof(int));
		//LOGF_TRACE("SELECTION = %d", selection /*, this->mainMenuEvent.raised_data*/);
		this->resetEvent(&this->mainMenuEvent);
		switch (selection) {
		case -4: //Prev
			if (boGraphMode) //4 Graph mode
				this->gmenuView.movprevpage();
			else
				this->menuView.movePrevPage();
			break;
		case -5: //Next
			if (boGraphMode) //4 Graph mode
				this->gmenuView.movnextpage();
			else
				this->menuView.moveNextPage();
			break;
		case 0: //OK
			if (WF_ID_OK_KEY != 0)
				return WF_ID_OK_KEY;
		default:
			//this->startStatusBar();
			if (boGraphMode) //4 Graph mode
				this->gmenuView.abort();  //Daee 09/05/2017
			else
				this->menuView.abort();
			return selection;
		}
	}

	if (evt_peek_by_handle(this->timerWaiter, &this->timerEvent, 1) > 0) {
		evt_get_by_handle(this->timerWaiter, &this->timerEvent, 1);
		evt_stop_timer(this->timerEvent.handle);
		this->setTimer(this->timerID, this->timerTOUT);
		if (boGraphMode) //4 Graph mode
			this->gmenuView.abort();  //Daee 09/05/2017
		else
			this->menuView.abort();
		return this->timerID;
	}

	if (evt_peek_by_handle(this->vhqWaiter, &this->vhqEvent, 1) > 0) {
		evt_get_by_handle(this->vhqWaiter, &this->vhqEvent, 1);
		this->resetEvent(&this->vhqEvent);
		if (processVHQNotification()) {
			if (boGraphMode) //4 Graph mode
				this->gmenuView.abort();  //Daee 09/05/2017
			else
				this->menuView.abort();
			return EVT_VHQ;
		}
	}

	if ((idTimer = timers.checkTimers()) != -1) {
		LOGF_TRACE("idTimer [%d]", idTimer);
		if (boGraphMode) //4 Graph mode
			this->gmenuView.abort();  //Daee 09/05/2017
		else
			this->menuView.abort();
		return idTimer;
	}

	if (evt_peek_by_handle(this->ipcWaiter, &this->ipcEvent, 1) > 0) {
		evt_get_by_handle(this->ipcWaiter, &this->ipcEvent, 1);
		this->resetEvent(&this->ipcEvent);
		if (boGraphMode) //4 Graph mode
			this->gmenuView.abort();  //Daee 09/05/2017
		else
			this->menuView.abort();
		return EVT_IPC_IN;
	}

	if (this->ipcServer) {
		if (!this->ipcServer->isConnected()) {
			this->ipcServer->accept();
		}
		/*
		 else {
		 this->ipcServer->receive(1000, &readFromIPCServer);
		 LOGF_TRACE("RECIBIDOS = %d", readFromIPCServer);
		 }
		 */
	}

	if (MSR_DataAvailable() == 1) {
		if (boGraphMode) //4 Graph mode
			this->gmenuView.abort();
		else
			this->menuView.abort();
		return EVT_CARD_SWIPE;
	}

	if (this->emvManager.isCardInserted()) {
		if (boGraphMode) //4 Graph mode
			this->gmenuView.abort();
		else
			this->menuView.abort();
		return EVT_CARD_INSERT;
	}

	/*
	 if(evt_peek_by_handle(this->cardWaiter, &this->cardEvent,  1)>0) {
	 evt_get_by_handle(cardWaiter, &this->cardEvent, 1);
	 this->resetEvent(&this->cardEvent);

	 unsigned char buffer[128];
	 unsigned short len=sizeof(buffer);
	 unsigned char usedTech;
	 memset(buffer,0,len);
	 int rc = cts_WaitSelection(&usedTech, buffer, &len, 0);
	 LOGF_TRACE("WAIT SELECTION = %d", rc);
	 //MSR_Deactivate();
	 //this->startTecSelection();
	 return(EVT_TEC_SELECTION_DONE);
	 }
	 */

	return Application::SUCCESS;
}

Application::APP_RESULT Application::onStop() {
	LOGF_TRACE("Application::onStop()");
	return Application::SUCCESS;
}

Application::APP_RESULT Application::onDestroy() {
	delete this->context;
	delete this->dictionary;
	evt_destroy_waiter(this->mainMenuWaiter);
	evt_destroy_waiter(this->timerWaiter);
	evt_destroy_waiter(this->ipcWaiter);

	LOGF_TRACE("Application::onDestroy()");
	LOGAPI_DEINIT();
	return Application::SUCCESS;
}

std::string Application::getName() const {
	return name;
}




/**
 * @pre bla bla bla
 * @post ble ble ble
 */
void Application::initializeLog() {
	LOGAPI_INIT(this->name.c_str());
	LOGAPI_SETOUTPUT(LOGAPI_ALL);
	LOGAPI_SETLEVEL(LOGAPI_TRACE);
	LOGAPI_SET_VERBOSITY(LOGAPI_VERB_FILE_LINE);
}


void Application::resetEvent(Event *event) {
	UID id = event->id;
	memset(event, 0, sizeof(Event));
	event->id = evt_make_uid(1, id);
}


//######################################################################################################
// MAIN MENU
//######################################################################################################

void Application::startStatusBar() {
	int retval = vfigui::uiLayout(this->curLayout.c_str());
	std::string htmlName = "StatusBar.html";
	std::map<std::string, std::string> values;
	//retval = vfisysinfo::sysStartStatusbarURL(1, htmlName, values, NULL);
	retval = vfisysinfo::sysStartStatusbarURL(1, htmlName, values, Application::statusbar_callback, (void*) this);

}

void Application::statusbar_callback(void *data, int region_id, std::map<std::string, std::string> &values) {

	Application *thisObj = (Application*) data;
	std::string sNamefield = "";

	if (region_id == 1) {

		enum com_ErrorCodes com_errno;
		char buf[90] = { 0 };
		char chSig[16] = { 0 };

		int inSig = 0;
		std::string sTypeNet = "";

		switch (thisObj->commWrapper.getNetworkType()) {
		case COM_NETWORK_TYPE_NONE:
			sTypeNet = "NONE";
			thisObj->signal_level = 1;
			sNamefield = "sys_mob_netw_signal_level_none";
			values["sys_mob_netw_signal_level_eth"] = "false";
			values["sys_mob_netw_signal_level_gprs"] = "false";
			values["sys_mob_netw_signal_level_dial"] = "false";
			values["sys_mob_netw_signal_level_wifi"] = "false";
			values["sys_mob_netw_signal_level_raw"] = "false";
			break;
		case COM_NETWORK_TYPE_LAN:
			sTypeNet = "LAN";

			sNamefield = "sys_mob_netw_signal_level_eth";
			values["sys_mob_netw_signal_level_none"] = "false";
			values["sys_mob_netw_signal_level_gprs"] = "false";
			values["sys_mob_netw_signal_level_dial"] = "false";
			values["sys_mob_netw_signal_level_wifi"] = "false";
			values["sys_mob_netw_signal_level_raw"] = "false";
			com_GetDevicePropertyInt(COM_PROP_ETH_0_LINK_STATUS, &inSig, &com_errno);
			thisObj->signal_level = inSig; // 1 is returned for link up, 0 is returned for link down
			break;
		case COM_NETWORK_TYPE_PPP_MODEM:
			sTypeNet = "DIAL";

			sNamefield = "sys_mob_netw_signal_level_dial";
			values["sys_mob_netw_signal_level_none"] = "false";
			values["sys_mob_netw_signal_level_gprs"] = "false";
			values["sys_mob_netw_signal_level_eth"] = "false";
			values["sys_mob_netw_signal_level_wifi"] = "false";
			values["sys_mob_netw_signal_level_raw"] = "false";
			break;
		case COM_NETWORK_TYPE_PPP_GPRS:

			sNamefield = "sys_mob_netw_signal_level_gprs";
			values["sys_mob_netw_signal_level_none"] = "false";
			values["sys_mob_netw_signal_level_eth"] = "false";
			values["sys_mob_netw_signal_level_dial"] = "false";
			values["sys_mob_netw_signal_level_wifi"] = "false";
			values["sys_mob_netw_signal_level_raw"] = "false";

			com_GetDevicePropertyInt(COM_PROP_GSM_SIGNAL_PERCENTAGE, &inSig, &com_errno);
			if (inSig <= 0)
				thisObj->signal_level = 0; // 0..5, update level value for next refresh
			else
				thisObj->signal_level = (int) ((inSig * 5) / 100);

			LOGF_TRACE("COM_PROP_GSM_SIGNAL_PERCENTAGE [%d] ", inSig);
			LOGF_TRACE("thisObj->signal_level [%d] ", thisObj->signal_level);

			sprintf(chSig, "%d", inSig);
			values["signal_strength"] = std::string(chSig) + "%";

			inSig = -1;
			thisObj->inGprsTech = -1;
			if (com_GetDevicePropertyInt(COM_PROP_RADIO_ACCESS_TECH, &inSig, &com_errno) == 0)
				thisObj->inGprsTech = inSig;
			else
				thisObj->inGprsTech = inSig;

			LOGF_TRACE("***2G or 3G***  [%d] ", thisObj->inGprsTech);
			if (thisObj->inGprsTech == COM_GPRS_ACT_3G)
				sTypeNet = "3G";
			else if (thisObj->inGprsTech == COM_GPRS_ACT_2G)
				sTypeNet = "2G";
			else
				sTypeNet = "NONE";

			break;
		case COM_NETWORK_TYPE_WLAN:
			sTypeNet = "WI-FI";

			LOGF_TRACE("SSID : %s", sTypeNet.c_str());

			sNamefield = "sys_mob_netw_signal_level_wifi";
			values["sys_mob_netw_signal_level_none"] = "false";
			values["sys_mob_netw_signal_level_gprs"] = "false";
			values["sys_mob_netw_signal_level_dial"] = "false";
			values["sys_mob_netw_signal_level_eth"] = "false";
			values["sys_mob_netw_signal_level_raw"] = "false";

			com_GetDevicePropertyInt(COM_PROP_WLAN_SIGNAL_PERCENTAGE, &inSig, &com_errno);
			thisObj->signal_level = ((inSig + 1) % 6); // 0..5, update level value for next refresh
			break;
		case COM_NETWORK_TYPE_PPP_SERIAL:
			sTypeNet = "RAW";
			sNamefield = "sys_mob_netw_signal_level_raw";
			values["sys_mob_netw_signal_level_none"] = "false";
			values["sys_mob_netw_signal_level_gprs"] = "false";
			values["sys_mob_netw_signal_level_dial"] = "false";
			values["sys_mob_netw_signal_level_wifi"] = "false";
			values["sys_mob_netw_signal_level_eth"] = "false";
			break;
		}

		LOGF_TRACE("getNetworkType [%s] ", sTypeNet.c_str());
		values["sys_mob_netw_type"] = sTypeNet;

		LOGF_TRACE("COM_SIGNAL_PERCENTAGE 1 [%d] ", thisObj->signal_level);
		thisObj->signal_level=((thisObj->signal_level+1)%6); // 0..5, update level value for next refresh

		sprintf(buf, "%d", thisObj->signal_level);
		values["sys_mob_netw_signal_level"]=std::string(buf);
		values[sNamefield] = std::string(buf);

		LOGF_TRACE("getNetworkType [%d] ", thisObj->commWrapper.getNetworkType());

	}
}


void Application::addMainMenuItem(std::string label, int id, bool passProtected) {
	if (boGraphMode) //4 Graph mode
		this->gmenuView.inAddItemMenu(label, id, passProtected);
	else
		this->menuView.addMenuItem(label, id, passProtected);
}

void Application::addMainMenuItem(std::string label, int id, bool passProtected, int parentID) {
	if (boGraphMode) //4 Graph mode
		(parentID != 0) ? this->gmenuView.inAddItemMenu(parentID, label, id, passProtected) : this->gmenuView.inAddItemMenu(label, id, passProtected);
	else
		(parentID != 0) ? this->menuView.addMenuItem(label, id, passProtected, parentID) : this->menuView.addMenuItem(label, id, passProtected);
}

void Application::cleanMainMenu() {
	this->menuView.cleanMenu();
}

int Application::displayMainMenu(std::string title, std::string password) {
	//this->startStatusBar();

	if (boGraphMode) //4 Graph mode
	{
		gmenuView.setPasswordOptions(this->dictionary->getToken("core_pass_prompt"), password);
		gmenuView.inDrawMainMenu();
	} else {
		menuView.setRootTitle(title);
		menuView.setPasswordOptions(this->dictionary->getToken("core_pass_prompt"), password);
		menuView.showAsync();
	}
	return SUCCESS;
}


void Application::setTimer(int id, unsigned int timeout) {
	this->timerEvent.id = evt_make_uid_os(1, OS_EVT_TIMER);
	this->timerEvent.handle = evt_start_timer(timeout);
	evt_destroy_waiter(this->timerWaiter);
	this->timerWaiter = evt_init_waiter(&this->timerEvent, 1);
	this->timerTOUT = timeout;
	this->timerID = id;
}





//######################################################################################################
// WORKFLOWS
//######################################################################################################

Application::APP_RESULT Application::runWorkflow(Workflow *wf, void* transactionData) {
	Task *task;
	Task *subtask;
	int res = SUCCESS;
	AlertView alertView;
	std::string jumpToTask;

	core::Error::setCode("");
	core::Error::setDescription("");

	this->context->transactionData = transactionData;
	this->context->setCurrentWorkflowName(wf->getName());
	this->context->setCurrentWorkflowID(wf->getID());

	//vfisysinfo::sysStopStatusbar(1);
	//vfigui::uiLayout("layout");

	setAppStatusVHQ(BUSY,false);

	task = wf->getFirstTask();
	while (task) {
		LOGF_TRACE("TASK NAME = %s", task->getName().c_str());
		res = task->execute(this->context);
		if (res != SUCCESS)
			break;

		jumpToTask = task->getJumpToTask();
		if (!jumpToTask.empty()) {
			task->setJumpToTask("");
			task = wf->getTaskByName(jumpToTask);
			if (!task) {
				res = FAILURE;
				break;
			}
			continue;
		} else {
			subtask = task->getFirstSubtask();
			while (subtask) {
				LOGF_TRACE("TASK NAME = %s", subtask->getName().c_str());
				res = subtask->execute(this->context);
				if (res != SUCCESS)
					break;
				subtask = task->getNextSubtask();
			}
			if (res != SUCCESS)
				break;
		}
		task = wf->getNextTask();
	}

	//TODO: This should not be required, however closing EMV sessions, seems to affect MSR and following swipes are not even detected.
	this->initMSR();


	alertView.setHeaderTitle(wf->getName());

	if (res != SUCCESS) {
		this->runOnAbortWorkflow(wf);
		switch(res) {
			case Task::CANCEL:
				alertView.setBodyTitle(this->dictionary->getToken("core_task_cancelled"));
				//vfisysinfo::sysBeepError(buzzerVolume);
				alertView.show(AlertView::TYPE_ERROR);
				if(!vhq->getEvtStatus(INSTALLDL))
					setAppStatusVHQ(FREE,false);
				return FAILURE;

			case Task::TIMEOUT:
				alertView.setBodyTitle(this->dictionary->getToken("core_task_timed_out"));
				//vfisysinfo::sysBeepError(buzzerVolume);
				alertView.show(AlertView::TYPE_WARNING);
				if(!vhq->getEvtStatus(INSTALLDL))
					setAppStatusVHQ(FREE,false);
				return FAILURE;

			case Task::FAILURE:
				alertView.setBodyTitle(this->dictionary->getToken("core_task_failed"));
				if(Error::getCode().size()) {
					alertView.setBodyMessage(this->dictionary->getToken(Error::getCode()));
				}
				else if(Error::getDescription().size()) {
					alertView.setBodyMessage(Error::getDescription());
				}
				//vfisysinfo::sysBeepError(buzzerVolume);
				alertView.show(AlertView::TYPE_ERROR);
				if(!vhq->getEvtStatus(INSTALLDL))
					setAppStatusVHQ(FREE,false);
				return FAILURE;
			case Task::EXIT:
				if(!vhq->getEvtStatus(INSTALLDL))
					setAppStatusVHQ(FREE,false);
				return SUCCESS;
		}
	}

	//vfisysinfo::sysBeepNormal(buzzerVolume);

	if (wf->getShowCompletionMsg()) {
		alertView.setBodyTitle(this->dictionary->getToken("core_wf_completed"));
		alertView.show(AlertView::TYPE_OK);
	}

	if(!vhq->getEvtStatus(INSTALLDL))
		setAppStatusVHQ(FREE,false);

	return SUCCESS;
}

/**
 * @brief Executed by Application when the workflows aborts with a negative result (not SUCCESS). Results from tasks execution are not checked.
 * @param wf
 * @return
 */
Application::APP_RESULT Application::runOnAbortWorkflow(Workflow *wf) {
	Task *task;
	Task *subtask;
	int res;

	task = wf->getFirstOnAbortTask();
	while (task) {
		LOGF_TRACE("TASK NAME = %s", task->getName().c_str());

		res = task->execute(this->context);
		if (res != SUCCESS)
			break;

		subtask = task->getFirstSubtask();
		while (subtask) {
			LOGF_TRACE("TASK NAME = %s", subtask->getName().c_str());
			res = subtask->execute(this->context);
			if (res != SUCCESS)
				break;
			subtask = task->getNextSubtask();
		}
		if (res != SUCCESS)
			break;
		task = wf->getNextOnAbortTask();
	}

	return SUCCESS;
}


int Application::printerErrorCallback(int error, void* thisObj) {
	AlertView alertView;
	Application* thisObject = static_cast<Application*>(thisObj);

	alertView.setHeaderTitle(thisObject->dictionary->getToken("core_prt_status"));

	switch (error) {
	case PrinterManager::FAILURE:
		alertView.setBodyTitle(thisObject->dictionary->getToken("core_prt_error"));
		break;
	case PrinterManager::PAPER_END:
		alertView.setBodyTitle(thisObject->dictionary->getToken("core_prt_no_paper"));
		break;
	case PrinterManager::NO_PRINTER:
		alertView.setBodyTitle(thisObject->dictionary->getToken("core_prt_not_found"));
		break;
	case PrinterManager::BUSY:
		alertView.setBodyTitle(thisObject->dictionary->getToken("core_prt_busy"));
		break;
	}

	alertView.show(AlertView::TYPE_ERROR);

	return 0;
}

int Application::emvADKTextDisplayCallback(int error, void* thisObj)
{
	AlertView alertView;
	AlertView::ALERT_VIEW_TYPE type = AlertView::TYPE_INFO;
	std::string msg="";
	Application* thisObject = static_cast<Application*>(thisObj);
	Dictionary *dict = new Dictionary();

#ifdef _VRXEVO
	if(dict->open("dictionary.db")!=Dictionary::SUCCESS) return FAILURE;
#else
	if (dict->open("flash/dictionary.db") != Dictionary::SUCCESS)
		return FAILURE;
#endif

	alertView.setHeaderTitle(dict->getToken("core_emv_adk_txt_hdr")); //REVD

	switch(error)
	{
		case EMV_ADK_TXT_NO_TXT:
			break;
		case EMV_ADK_TXT_REFUND_CONF_AMOUNT:
			break;
		case EMV_ADK_TXT_AMOUNT:
			break;
		case EMV_ADK_TXT_3AMO_TIP:
			break;
		case EMV_ADK_TXT_3AMO_CASHBACK:
			break;
		case EMV_ADK_TXT_APPROVED:
		case EMV_ADK_TXT_AUTH_APPROVED:
			msg = dict->getToken("core_emv_adk_txt_approved");
			type = AlertView::TYPE_OK;
		    break;
		case EMV_ADK_TXT_DECLINED:
		case EMV_ADK_TXT_AUTH_DECLINED:
			msg = dict->getToken("core_emv_adk_txt_declined");
			type = AlertView::TYPE_ERROR;
		    break;
		case EMV_ADK_TXT_NOT_ACCEPTED:
			msg = dict->getToken("core_emv_adk_txt_not_accepted");
			type = AlertView::TYPE_ERROR;
		    break;
		case EMV_ADK_TXT_CARD_ERROR:
		case EMV_ADK_TXT_PROCESSING_ERROR:
			msg = dict->getToken("core_emv_adk_txt_card_error");
			type = AlertView::TYPE_ERROR;
		    break;
		case EMV_ADK_TXT_CARD_READ_OK:
			msg = dict->getToken("core_emv_adk_txt_card_read_ok");
			type = AlertView::TYPE_OK;
		    break;
		case EMV_ADK_TXT_AUTHORIZING:
			msg = dict->getToken("core_emv_adk_txt_authorizing");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXT_REMOVE_CARD:
			msg = dict->getToken("core_emv_adk_txt_remove_card");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXT_USE_CHIP_READER:
			msg = dict->getToken("core_emv_adk_txt_use_chip_reader");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXT_USE_MAG_STRIPE:
			msg = dict->getToken("core_emv_adk_txt_use_mag_stripe");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXT_VOICEAUT:
			break;
		case EMV_ADK_TXT_SEE_PHONE:
			msg = dict->getToken("core_emv_adk_txt_please_see_phone");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXT_RETAP_SAME:
		case EMV_ADK_TXT_RETAP_SAME_L1:
			msg = dict->getToken("core_emv_adk_txt_please_retap_samecard");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXT_2_CARDS_IN_FIELD:
			msg = dict->getToken("core_emv_adk_txt_only_one_card");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXT_CARD_READ_COMPLETE:
			break;

		//1 Emv Common Interface Error
		case EMV_ADK_FALLBACK_CHIP_ONLY:
			msg = dict->getToken("core_emv_adk_txt_use_chip_reader");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_2_CTLS_CARDS:
			msg = dict->getToken("core_emv_adk_txt_only_one_card");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_TXN_CTLS_L1_ERR:
			msg = dict->getToken("core_emv_adk_txt_card_error");
			type = AlertView::TYPE_ERROR;
		    break;
		case EMV_ADK_TXN_CTLS_EMPTY_LIST:
		case EMV_ADK_TXN_CTLS_EMV_USE_OTHER_CARD:
			msg = dict->getToken("core_emv_adk_txt_use_chip_mrs_other_card");
			type = AlertView::TYPE_INFO;
		    break;
		case EMV_ADK_CTLS_DOMESTIC_ONLY_NOT_READABLE:
			msg = dict->getToken("core_emv_adk_txt_card_not_suported");
			type = AlertView::TYPE_INFO;
		    break;
	}

	if(! msg.empty())
	{
		alertView.setInputTimeOut(1);
		alertView.setBodyTitle(msg);
		thisObject->emvADKDspResult = (int)alertView.show(type);
	}
	delete dict;
	return 0;
}



Dictionary* Application::getDictionary() {
	return this->dictionary;
}

void Application::initMSR() {
	MSR_Deactivate();
	unsigned char options[9];

	memset(options, 0, sizeof(options));
	options[0] = MSR_UX_ENHANCEMENTS;
	options[0] |= MSR_DETECT_ISO;
	options[0] |= 8; 									// 8 significa MSR_LEDS;
	MSR_SetOptions(options, 1);
	MSR_Activate(NULL, 0);
}

void Application::playVideoInit() {
	gmenuView.inDisplayVideoInit();
}

void Application::clearMenu() {
	if (boGraphMode)
		gmenuView.inClearMenu();
	else
		menuView.clearMenu();
}

bool Application::processVHQNotification() {
	core::AlertView view;
	AlertView::ALERT_VIEW_TYPE ViewType = AlertView::TYPE_INFO;
	bool boNotify = false;
	std::string temp;
	bool boVal = false;

	LOGF_TRACE("processVHQNotification");

	if(boVHQNotify)
	{
		if(vhq->isAppRegister() == AGENT_NOT_RUNNING)
		{
			LOGF_TRACE("VHQ AGENT NOT RUNNING !!!!");
			temp = dictionary->getToken("core_vhq_agent_not_running");
			ViewType = core::AlertView::TYPE_ERROR;
				
			boVHQNotify=false;
			boNotify=true;
		}
		else if(vhq_evt_notify.find(REBOOT) != vhq_evt_notify.end() && vhq->getEvtStatus(REBOOT))
		{
			LOGF_TRACE("VHQ AGENT REBOOT APPLICATION !!!!");
			temp = dictionary->getToken("core_vhq_reboot_device");

			if(vhq_evt_notify.find(REBOOT)->second)
				vhq->clearEvtStatus(REBOOT );

			boNotify=true;
		}
		else if(vhq_evt_notify.find(RESTART) != vhq_evt_notify.end() && vhq->getEvtStatus(RESTART))
		{
			LOGF_TRACE("VHQ AGENT RESTART APP !!!!");
			temp = dictionary->getToken("core_vhq_restart_app");

			if(vhq_evt_notify.find(RESTART)->second)
				vhq->clearEvtStatus(RESTART);

			boNotify=true;
		}
		else if(vhq_evt_notify.find(DLSTARTED) != vhq_evt_notify.end() && vhq->getEvtStatus(DLSTARTED))
		{
			LOGF_TRACE("VHQ AGENT STARTED DOWNLOAD !!!!");
			temp = dictionary->getToken("core_vhq_start_dl");

			if(vhq_evt_notify.find(DLSTARTED)->second)
				vhq->clearEvtStatus(DLSTARTED);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(DLPERCENT) != vhq_evt_notify.end() && vhq->getEvtStatus(DLPERCENT))
		{
			LOGF_TRACE("VHQ AGENT PERCENT DOWNLOAD !!!!");
			temp=dictionary->getToken("core_vhq_percent_dl");
			temp+="\n\n" + vhq->stPercentDownload() + " %";

			if(vhq_evt_notify.find(DLPERCENT)->second)
				vhq->clearEvtStatus(DLPERCENT);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(DLCOMPLETE) != vhq_evt_notify.end() && vhq->getEvtStatus(DLCOMPLETE))
		{
			LOGF_TRACE("VHQ AGENT COMPLETE DOWNLOAD !!!!");
			temp=dictionary->getToken("core_vhq_finish_dl");
			if(vhq_evt_notify.find(DLCOMPLETE)->second)
				vhq->clearEvtStatus(DLCOMPLETE);

			ViewType = AlertView::TYPE_OK;

			boNotify=true;
		}
		else if (vhq_evt_notify.find(INSTALLDL) != vhq_evt_notify.end() && vhq->getEvtStatus(INSTALLDL))
		{
			LOGF_TRACE("VHQ AGENT INSTALL DOWNLOAD !!!!");
			temp=dictionary->getToken("core_vhq_ready_install");
			if(vhq_evt_notify.find(INSTALLDL)->second)
			{
				LOGF_TRACE("clear Evt installDL !!!!");
				vhq->clearEvtStatus(INSTALLDL);
			}

			boNotify=true;
		}
		else if (vhq_evt_notify.find(MAINTNCEEND) != vhq_evt_notify.end() && vhq->getEvtStatus(MAINTNCEEND))
		{
			LOGF_TRACE("VHQ AGENT MAINTNCEEND  !!!!");
			temp=dictionary->getToken("core_vhq_maintc_end");
			if(vhq_evt_notify.find(MAINTNCEEND)->second)
				vhq->clearEvtStatus(MAINTNCEEND);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(HEARTBEATRES) != vhq_evt_notify.end() && vhq->getEvtStatus(HEARTBEATRES))
		{
			LOGF_TRACE("VHQ AGENT HEARTBEAT RESULT !!!!");
			temp=dictionary->getToken("core_vhq_heartbeat_res");
			if(vhq->heartbeatResult() == SUCCESS)
			{
				temp+= "\n\n" + dictionary->getToken("core_vhq_sucessful");
				ViewType = AlertView::TYPE_OK;
			}
			else
			{
				temp+= "\n\n" + dictionary->getToken("core_vhq_fail");
				ViewType = AlertView::TYPE_ERROR;
			}
			if(vhq_evt_notify.find(HEARTBEATRES)->second)
				vhq->clearEvtStatus(HEARTBEATRES);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(CONTACTSERVERSTART) != vhq_evt_notify.end() && vhq->getEvtStatus(CONTACTSERVERSTART))
		{
			LOGF_TRACE("VHQ AGENT CONTACT SERVER START !!!!");
			temp=dictionary->getToken("core_vhq_conservr_start");
			if(vhq_evt_notify.find(CONTACTSERVERSTART)->second)
				vhq->clearEvtStatus(CONTACTSERVERSTART);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(CONTACTSERVEREND) != vhq_evt_notify.end() && vhq->getEvtStatus(CONTACTSERVEREND))
		{
			LOGF_TRACE("VHQ AGENT CONTACT SERVER END !!!!");
			temp=dictionary->getToken("core_vhq_conservr_end");
			if(vhq_evt_notify.find(CONTACTSERVEREND)->second)
				vhq->clearEvtStatus(CONTACTSERVEREND);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(CONTACTSERVERAPPROVAL) != vhq_evt_notify.end() && vhq->getEvtStatus(CONTACTSERVERAPPROVAL))
		{
			LOGF_TRACE("VHQ AGENT CONTACT SERVER APPROVAL !!!!");
			temp=dictionary->getToken("core_vhq_conservr_approval");
			if(vhq_evt_notify.find(CONTACTSERVERAPPROVAL)->second)
				vhq->clearEvtStatus(CONTACTSERVERAPPROVAL);

			ViewType = AlertView::TYPE_OK;

			boNotify=true;
		}
		else if (vhq_evt_notify.find(CONTENTUPDATES) != vhq_evt_notify.end() && vhq->getEvtStatus(CONTENTUPDATES))
		{
			LOGF_TRACE("VHQ AGENT CONTENT UPDATE !!!!");
			temp=dictionary->getToken("core_vhq_content_updt");
			if(vhq_evt_notify.find(CONTENTUPDATES)->second)
				vhq->clearEvtStatus(CONTENTUPDATES);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(CLOCKUPDATE) != vhq_evt_notify.end() && vhq->getEvtStatus(CLOCKUPDATE))
		{
			LOGF_TRACE("VHQ AGENT CLOCK UPDATE !!!!");
			temp=dictionary->getToken("core_vhq_clock_upd");
			if(vhq_evt_notify.find(CLOCKUPDATE)->second)
				vhq->clearEvtStatus(CLOCKUPDATE);

			ViewType = AlertView::TYPE_OK;

			boNotify=true;
		}
		else if (vhq_evt_notify.find(SERVERERRORS) != vhq_evt_notify.end() && vhq->getEvtStatus(SERVERERRORS))
		{
			char buff[10]={0};
			std::string err;
			LOGF_TRACE("VHQ AGENT SERVER ERRORS !!!!");
			temp=dictionary->getToken("core_vhq_server_errors");

			sprintf (buff," %d",vhq->serverError());
			err= buff;
			temp+= ": \n\n" + err;
			if(vhq_evt_notify.find(SERVERERRORS)->second)
				vhq->clearEvtStatus(SERVERERRORS);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(INSTALLSTATUS) != vhq_evt_notify.end() && vhq->getEvtStatus(INSTALLSTATUS))
		{
			LOGF_TRACE("VHQ AGENT INSTALL STATUS !!!!");
			temp=dictionary->getToken("core_vhq_instll_stat");
			if(vhq_evt_notify.find(INSTALLSTATUS)->second)
				vhq->clearEvtStatus(INSTALLSTATUS);

			boNotify=true;
		}
		else if (vhq_evt_notify.find(INSTALLPARAMS) != vhq_evt_notify.end() && vhq->getEvtStatus(INSTALLPARAMS))
		{
			LOGF_TRACE("VHQ AGENT INSTALL PARAMETERS !!!!");
			temp=dictionary->getToken("core_vhq_ready_install");
			if(vhq_evt_notify.find(INSTALLPARAMS)->second)
			{
				LOGF_TRACE("clear Evt installDL !!!!");
				vhq->clearEvtStatus(INSTALLPARAMS);
			}

			boNotify=true;
		}
		
		if(boNotify)
		{
			if(boGraphMode) //4 Graph mode
				this->gmenuView.abort();
			else
				this->menuView.abort();  
			
			view.setHeaderTitle("VHQ");  //REVD CHANGE ON DICTIONARY
			view.setBodyMessage(temp);

			vfisysinfo::sysBeepError(50);
			switch(view.show(ViewType)) 
			{
				case core::BaseView::OK:
					LOGF_TRACE("VHQ AGENT NOTIFY !!!!");
					break;
				case core::BaseView::TIMEOUT:
				case core::BaseView::CANCEL:
				case core::BaseView::ERROR:
					break;
			}
			boVal=true;
		}
	}

	return boVal;
}

bool Application::getVHQEvtStatus (VHQ_EVT Evt, bool clearEvt)
{
	bool boVal=false;
	
	//LOGF_TRACE(" -- getVHQEvtStatus -- ");

	if(boVHQNotify && vhq_evt_notify.find(Evt) != vhq_evt_notify.end() && vhq->isAppRegister() == SUCCESS)
	{
		boVal = vhq->getEvtStatus(Evt);

		if(clearEvt)
			vhq->clearEvtStatus(Evt);
	}
	
	//LOGF_TRACE(" boVal  [%d]",boVal);
	
	return boVal;
}

void Application::activateVHQNotify (bool boActivate)
{
	LOGF_TRACE(" -- activateVHQNotify -- ");
	
	boVHQNotify = boActivate;
	return;
}

void Application::activateEvtVHQNotify (VHQ_EVT Evt , bool boclear)
{
	LOGF_TRACE(" -- activateEvtVHQNotify -- ");
	
	vhq_evt_notify[Evt] = boclear;
	
	return;
}

Application::APP_RESULT Application::setAppStatusVHQ (VHQ_APPSTATUS appStatus , bool inmediately)
{
	APP_RESULT result = FAILURE;
	LOGF_TRACE(" -- setAppStatusVHQ -- ");

	if(boVHQNotify && vhq->isAppRegister() == SUCCESS)
	{
		if(vhq->setAppStatus(appStatus,inmediately) == SUCCESS)
			result = SUCCESS;
			
	}	
	return result;
}

void Application::setpathVHQParamFiles (std::string path )
{
	return vhq->setpathParamFiles(path);
}

void Application::addVHQParamFile ( std::string filename )
{
	return vhq->addParamFile(filename);;
}

bool Application::proccessVHQParams ( )
{
	bool boRet = false;

	boRet = vhq->processParameters();
	
	return boRet;
}
std::string Application::getJSONVHQParams ( )
{
	return vhq->getJSONParameters();
}

std::vector<std::string> Application::getSQLVHQParams (VHQ_SQL_PARAMS SQLTYPE , std::string NamePrimaryKey)
{
	if(NamePrimaryKey.empty())
		return vhq->getSQLVHQParameters(SQLTYPE);
	else
		return vhq->getSQLVHQParameters(SQLTYPE,NamePrimaryKey);
}	

void Application::addVHQCustomParam( std::string stParam,std::string value,VHQ_CUSTM_PRMTYPE TYPE)
{
	return vhq->addCustomParameter(stParam,value,TYPE);
}


void Application::t_setTimer(int id,unsigned int timeout)
{
	return timers.setTimer(id,timeout);
}

bool Application::checkTimer(int idTimer,bool clear)
{
	return timers.checkTimer(idTimer,clear);
}

int Application::checkTimers( )
{
	return timers.checkTimers();
}

bool Application::existTimer(int idTimer)
{
	return timers.existTimer(idTimer);
}

Application::APP_RESULT Application::setIdleContent (std::string key , std::string value)
{
	gmenuView.inSetIdleContent( key, value);
	return SUCCESS;
}


void Application::returnToHomePage(){
	if(boGraphMode) //4 Graph mode
		this->gmenuView.movhomepage();
	else
		this->menuView.moveHomePage();
}

void Application::setOKKeyWorkflowID(int workflowid) {
	WF_ID_OK_KEY = workflowid;
}

double Application::getIdleTime() {
	return difftime(time(0), menuView.lastActivity);
}

void Application::setCurrentWorkflowData(Workflow *wf){
	this->context->setCurrentWorkflowName(wf->getName());
	this->context->setCurrentWorkflowID(wf->getID());
}
