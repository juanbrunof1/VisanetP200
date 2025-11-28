#ifndef CORE_APPLICATION_APPLICATION_H_INCLUDED
#define CORE_APPLICATION_APPLICATION_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <map>
#include <string>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
#include <evt/libevt.h>
#include <html/gui.h>
// project headers -------------------------------------------------------------------------------------
#include "../Comms/CommWrapper.h"
#include "Context.h"
#include "Dictionary.h"
#include "../EMV/EMVCtlsManager.h"
#include "../EMV/EMVManager.h"
#include "IPCServer.h"
#include "../Print/PrinterManager.h"
#include "../Security/SecurityManager.h"
#include "../UI/Menuview.h"
#include "../UI/gMenuView.h"
#include "../Comms/CCPManager.h"
#include "../Utils/Timer.h"
#include "Workflow.h"
#include "../VHQ/VHQEnums.h"

namespace core {


class Application {
		int WF_ID_OK_KEY;
	public:
		typedef enum  {SUCCESS=0, FAILURE=1}  APP_RESULT;

		Application(std::string appName);
		virtual ~Application();

		static const std::string VERSION;


		virtual APP_RESULT onCreate(bool initLog);
		virtual APP_RESULT onStart(bool showSB);
		APP_RESULT startIPCServer(std::string pipeName);
		APP_RESULT stopIPCServer();
		IPCServer* getIPCServer();
		virtual int loop();
		void playVideoInit ();
		void clearMenu ();
		virtual APP_RESULT onStop();
		virtual APP_RESULT onDestroy();
		void addMainMenuItem(std::string label, int id, bool passProtected);
		void addMainMenuItem(std::string label, int id, bool passProtected, int parentID);
		void cleanMainMenu();
		void setTimer(int id, unsigned int timeout);
		int displayMainMenu(std::string title, std::string password);
		void startStatusBar();

		std::string getName() const;

		APP_RESULT runWorkflow(Workflow *wf, void* transactionData);

		APP_RESULT setParamsDB(std::string fileName);
		Database* getParamsDB();

		Dictionary* getDictionary();
		
		bool processVHQNotification ();
		void setpathVHQParamFiles (std::string path );
		void addVHQParamFile ( std::string filename );
		bool proccessVHQParams( );
		std::string getJSONVHQParams ( );
		std::vector<std::string> getSQLVHQParams (VHQ_SQL_PARAMS SQLTYPE , std::string NamePrimaryKey);
		void addVHQCustomParam( std::string stParam, std::string value,VHQ_CUSTM_PRMTYPE TYPE);
		
		bool getVHQEvtStatus (VHQ_EVT Evt, bool clearEvt=true);
		void activateVHQNotify (bool boActivate);
		void activateEvtVHQNotify (VHQ_EVT Evt , bool boclear);
		APP_RESULT setAppStatusVHQ (VHQ_APPSTATUS appStatus , bool inmediately=true);
		APP_RESULT setIdleContent (std::string key , std::string value);


		void t_setTimer(int id,unsigned int timeout);
		bool checkTimer(int idTimer,bool clear = false);
		int  checkTimers( );
		bool existTimer(int idTimer);
		void returnToHomePage();
		int signal_level;
		int inGprsTech;
		void setOKKeyWorkflowID(int workflowid);

		double getIdleTime();
		void setBuzzerVolume(int volume);
		static void *run_ipc(void * data); // PGC Migracion ADK 4.7.5
		int run_ipcServer(); // PGC Migracion ADK 4.7.5
	protected:

		class MenuItem {
			public:
				std::string label;
				int value;
				std::vector<MenuItem> children;
		};

		std::string name;
		MenuView menuView;
		gMenuView gmenuView;
		bool boGraphMode;
		std::string curLayout;
		bool boVHQNotify;
		std::map<VHQ_EVT,bool> vhq_evt_notify;
		

		void initializeLog();
		void initializeGUI();
		void startStatusbar();
		bool showSB;

		MenuItem* findMenuItem(std::vector<MenuItem>* menuItems, int menuItemID, bool recursively);
		std::vector<MenuItem>* getMenuChildren(std::vector<MenuItem>* menuItems, int parentMenuID);
		MenuItem* currentParentMenu;
	
		void resetEvent(Event *event);
		WaiterHandle mainMenuWaiter;
		WaiterHandle timerWaiter;
		WaiterHandle ipcWaiter;
		WaiterHandle vhqWaiter;
		Event mainMenuEvent;
		Event timerEvent;
		Event ipcEvent;
		Event vhqEvent;
		unsigned int timerTOUT;
		int timerID;

		Dictionary *dictionary;
		Context* context;
		int buzzerVolume;
		CommWrapper commWrapper;
		EMVManager emvManager;
		EMVCtlsManager emvCtlsManager;
		PrinterManager printerManager;
		SecurityManager secManager;
		IPCServer* ipcServer;
		core::VHQIf* vhq;
		Timer timers;
		CCPManager ccpManager;
		int emvADKDspResult;
		
		// jbf 20200618
		//int timeReboot;
		//int localTimeReboot;
		std::string szLocalTimeReboot;

		APP_RESULT runOnAbortWorkflow(Workflow *wf);

		static int printerErrorCallback(int error, void* thisObj);
		static int emvADKTextDisplayCallback(int error, void* thisObj);
		void initMSR();
		//JRS
		static void statusbar_callback(void *data, int region_id,std::map<std::string,std::string> &values);
		void setCurrentWorkflowData(Workflow *wf);

	};

};

#endif
