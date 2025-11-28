#ifndef CORE_APPLICATION_CONTEXT_H_INCLUDED
#define CORE_APPLICATION_CONTEXT_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
//#include "Application.h"
#include "../Comms/CommWrapper.h"
#include "../Database/Database.h"
#include "Dictionary.h"

//jbf 20210508
#include <emv/emv_ctls_interface.h>

#include "../EMV/EMVCtlsManager.h"
#include "../EMV/EMVManager.h"
#include "../Print/PrinterManager.h"
#include "../Security/SecurityManager.h"
#include "../Comms/CCPManager.h"
#include "../Utils/Timer.h"


namespace core {

class VHQIf;
	class Context {
		public:
			typedef enum  	{	SUCCESS=0,
								FAILURE=1 		}  CONTEXT_RESULT;


			friend class Application;

			CONTEXT_RESULT setParamsDB(std::string fileName);
			Database* getParamsDB();
			void *transactionData;
			CommWrapper* getCommManager();
			EMVCtlsManager* getEmvCtlsManager();
			EMVManager* getEmvManager();
			std::string getCurrentWorkflowName();
			int getCurrentWorkflowID();
			Dictionary* getDictionary();
			PrinterManager* getPrinterManager();
			SecurityManager* getSecManager();
			VHQIf* getVhqInterface();
			Timer* getTimerManager();
			CCPManager* getCCPManager();

			int getEmvADKDspResult();
			int *emvADKDspResult;

			int idleScreenID;
		private:
			Context();
			~Context();
			CONTEXT_RESULT initialize();
			void setCurrentWorkflowName(std::string name);
			void setCurrentWorkflowID(int id);
			void setCommManager(CommWrapper *commManager);
			void setEmvCtlsManager(EMVCtlsManager *emvCtlsManager);
			void setEmvManager(EMVManager *emvManager);
			void setDictionary(Dictionary* dictionary);
			void setPrinterManager(PrinterManager* printerManager);
			void setSecManager(SecurityManager* secManager);
			void setVhqInterface(VHQIf* vhqInterface);
			void setTimerManager(Timer* timers);
			void setCCPManager(CCPManager* ccpManager);

			Database* paramsDB;
			CommWrapper* commManager;
			EMVCtlsManager* emvCtlsManager;
			EMVManager* emvManager;
			PrinterManager* printerManager;
			Dictionary *dictionary;
			SecurityManager* secManager;
			VHQIf* vhqInterface;
			Timer* timermanager;
			CCPManager *ccpManager;
			std::string currentWorkflowName;
			int currentWorkflowID;


	};
}

#endif
