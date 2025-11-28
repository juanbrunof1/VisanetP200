/*
 * WorkFlowManager.cpp
 *
 *  Created on: 20/6/2017
 *      Author: RaudiS1
 */

#include "WorkFlowManager.h"
#include "Thread/Thread.h"
#include <syslog.h>
#include <log/liblog.h>
#include <log/logapi_stream.hpp>
//jbf tempo #include <svcmgr/svc_mplayer.h>
#include <svcmgr/svc_mplayer.h>
#include <log/syslogcmd.h>
#include "TransactionData.h"
#include "IdleScreen.h"
//jbf tempo #include <svcmgr/svc_sound.h>
#include <svcmgr/svc_sound.h>
#include <sysinfo/sysbeep.h>
#include <unistd.h> //pgc 22May21
extern "C"{
//jbf tempo	#include <buzzer.h>
#include <buzzer.h>
}


#include <Application/Context.h>
#include "TransactionData.h"
#include "Comm/ECR.h"
#include "Comm/ECRClient.h"
#include "Comm/ECRMessage.h"

WorkFlowManager::WorkFlowManager() : firstRun(true) , gotoHome(false), gotoItems(false), gotoBines(false), workflow(NULL), result(WorkFlowIDs::BOOT) {
}

WorkFlowManager::~WorkFlowManager() {
	// TODO Auto-generated destructor stub
}

void WorkFlowManager::start()
{
		ECRMessage* msg;
		workflow = NULL;
		ECRClient::instance()->init();
		TransactionData* td = (TransactionData *)VSApplication::instance()->getTransactionData();
		bool wfExecuted;
		bool reconnect=false;
		
		int connectResult = -1;

		// jbf 20200728
		//ECRClient::instance()->connect();
		connectResult = ECRClient::instance()->connect();
		 ECRClient::instance()->setCablePlugged((connectResult == 0) ? true : false);
		LOGF_TRACE("* * * * * * * * * connectResult = %d * * * * * * * * * * ", connectResult);

		for(;;) {
			result = -1;
			wfExecuted = false;

			//while(!ECRClient::instance()->isConnected()) {
			//	ECRClient::instance()->disconnect();
			//	ECRClient::instance()->connect();
			//}


			if(firstRun) {
				firstRun=false;
				result = WorkFlowIDs::BOOT;
			}
			else {

					pthread_mutex_lock(&Thread::mutex);
					if(gotoHome) {
						gotoHome=false;					// GO HOME
						result = WorkFlowIDs::HOME;
					}
					else if (gotoItems) {
						gotoItems = false;
						result = WorkFlowIDs::ECR_PURCHASE_ITEM;
					}
					else{
						msg = this->processIncomingCMD(&reconnect);
						if(!msg) {
							if(td->commandType == CMD_EDIT_CONFIG) {
								LOGF_TRACE("result = WorkFlowIDs::ECR_EDIT_CONFIG = %d", WorkFlowIDs::ECR_EDIT_CONFIG);
								result = WorkFlowIDs::ECR_EDIT_CONFIG;
							}
							else if(td->commandType == CMD_EDIT_BINES) {
								LOGF_TRACE("result = WorkFlowIDs::ECR_EDIT_BINES = %d", WorkFlowIDs::ECR_EDIT_BINES);
								result = WorkFlowIDs::ECR_EDIT_BINES;
							}
							else {
								result = -1;
							}
						}
						else {
							result = td->commandType;
						}
						//LOGF_TRACE("WAITING FOR COMMAND");
						//pthread_cond_wait( &Thread::condition_var, &Thread::mutex ); // WAIT FOR COMMAND
						//result = VSApplication::instance()->resultByEvents();

					}
					pthread_mutex_unlock(&Thread::mutex);
			}


			ECRClient::instance()->flush();

			// LOGF_TRACE("JK: WorkFlowManager::start.lastResult=[%d]", lastResult);
			// LOGF_TRACE("JK: WorkFlowManager::start.result1=[%d].td->commandType1=[%d]", result, td->commandType);
			// LOGF_TRACE("JK: WorkFlowManager::start.VSApplication::instance()->getEntryMode()=[%d]", VSApplication::instance()->getEntryMode());
			// LOGF_TRACE("JK: WorkFlowManager::start.td->getIntVar(\"codeStatus\")1=[%d]", td->getIntVar("codeStatus"));
			if (((result == WorkFlowIDs::HOME) || (result == -1)) && (lastResult == WorkFlowIDs::ECR_CARD_REQUEST) && (td->getIntVar("codeStatus") == 0x03)) {
				result = WorkFlowIDs::ECR_CARD_REMOVE;
				td->setIntVar("codeStatus", 0x00);
			}
			else if (lastResult == WorkFlowIDs::ECR_CARD_REMOVE) {
				result = WorkFlowIDs::HOME;
				td->setIntVar("codeStatus", 0x00);
			}
			switch(result) {
				case WorkFlowIDs::BOOT:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, VSApplication::instance()->getDictionary()->getToken("wf_name_boot"));
					break;
				case WorkFlowIDs::HOME:
					if (td->entryMode != TransactionData::ENTRY_MODE_CHIP) {
						workflow = wff.createWorkflow((WorkFlowIDs::type)result, "IDLE");
					}
					break;
				case WorkFlowIDs::ECR_CONFIG:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "CONFIGURACION");
					break;
				case WorkFlowIDs::ECR_CARD_REQUEST:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "VENTA");
					break;
				case WorkFlowIDs::ECR_CARD_REMOVE:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result,"VENTA");
					break;
				case WorkFlowIDs::ECR_ONLINE_TRANSACTION_STATUS:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "VENTA");
					break;
				case WorkFlowIDs::ECR_PURCHASE_ITEM:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "VENTA");
					break;
				case WorkFlowIDs::INJECT_MASTER_KEY:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "INJECT MASTER KEY");
					break;
				case WorkFlowIDs::ECR_SIGNATURE:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "VENTA");
					break;
				case WorkFlowIDs::ECR_EDIT_CONFIG:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "ADMINISTRACION");
					break;
				case WorkFlowIDs::ECR_EDIT_BINES:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "ADMINISTRACION");
					break;
				case WorkFlowIDs::ECR_DSP:
					//if(lastResult == WorkFlowIDs::ECR_PURCHASE_ITEM){
						workflow = wff.createWorkflow((WorkFlowIDs::type)result, "VENTA");
					//}
					break;
				case WorkFlowIDs::ECR_READ_RAW_MSR:
					workflow = wff.createWorkflow((WorkFlowIDs::type)result, "VENTA");
					break;

			}

			if(workflow) {
				//pthread_mutex_lock(&Thread::mutex);
				VSApplication::instance()->executeWorkflow(workflow);
				delete workflow;
				workflow = NULL;
				wfExecuted = true;
				//pthread_mutex_unlock(&Thread::mutex);
			}

			if(msg) {
				int resultSend = ECRClient::instance()->send(msg->sendResponse(td));
				LOGF_TRACE("RESULT SEND OUT CMD");
				delete msg;
				msg = NULL;
			}

			// jbf 20200728
			// >>->> LOGF_TRACE("result = %d, reconnect = %d", td->commandType, (reconnect) ? 1 : 0);

			// LOGF_TRACE("JK: WorkFlowManager::start.result2=[%d].td->commandType=[%d]", result, td->commandType);
			// LOGF_TRACE("JK: WorkFlowManager::start.VSApplication::instance()->getEntryMode2()=[%d]", VSApplication::instance()->getEntryMode());
			// LOGF_TRACE("JK: WorkFlowManager::start.td->getIntVar(\"codeStatus\")2=[%d]", td->getIntVar("codeStatus"));
			switch(result) {
				case WorkFlowIDs::BOOT:
				case WorkFlowIDs::ECR_CARD_REMOVE:
				case WorkFlowIDs::ECR_CONFIG:
				case WorkFlowIDs::ECR_EDIT_CONFIG:
				case WorkFlowIDs::ECR_EDIT_BINES:
				case WorkFlowIDs::INJECT_MASTER_KEY:
					gotoHome = true;
					break;
				case WorkFlowIDs::HOME:
				case WorkFlowIDs::ECR_ONLINE_TRANSACTION_STATUS:
					gotoHome = false;
					break;
				case WorkFlowIDs::ECR_PURCHASE_ITEM:
					gotoHome = false;
					break;
				case WorkFlowIDs::ECR_DSP:
					//if(lastResult == WorkFlowIDs::ECR_PURCHASE_ITEM){
						gotoHome = VSApplication::instance()->goToHomeDSP();
						gotoItems = !gotoHome;
						gotoBines = !gotoHome;
					//}
					break;
				case WorkFlowIDs::ECR_CARD_REQUEST:
					gotoHome = VSApplication::instance()->getEntryMode() == 7;
					break;
				case WorkFlowIDs::ECR_SIGNATURE:
					gotoHome = VSApplication::instance()->getEntryMode() != 2;
					break;

				case WorkFlowIDs::ECR_READ_RAW_MSR:
					gotoHome = true;
					break;
			}


			//pthread_cond_signal(&Thread::condition_send);

			// BEEP CALL //

			if (wfExecuted) {
				LOGF_TRACE("BEEP!");
				if(VSApplication::instance()->isCommandProcessed()) {

					vfisysinfo::sysBeepNormal(VSApplication::instance()->getBeepVolume());
				} else {
					vfisysinfo::sysBeepError(VSApplication::instance()->getBeepVolume());
					gotoHome = true;
				}
			}


			if(gotoHome){
					sleep(1);
				pthread_cond_signal(&Thread::condition_idle);
			}
			lastResult = result;

			if(reconnect) {
				ECRClient::instance()->disconnect();
				
				// jbf 20200728
				//ECRClient::instance()->connect();
				connectResult = ECRClient::instance()->connect();
				 ECRClient::instance()->setCablePlugged((connectResult == 0) ? true : false);
				// >>->> LOGF_TRACE("* * * * * * * * * connectResult = %d * * * * * * * * * * ", connectResult);
			}

		}
}

ECRMessage* WorkFlowManager::processIncomingCMD(bool *reconnect) {
	int result;
	ECRCode ecrCodeResponse;
	ECRMessage* msg;
	TransactionData* td = (TransactionData *)VSApplication::instance()->getTransactionData();
	int errorCode;

	*reconnect = false;

	// jbf 20200728
	// >>->> LOGF_TRACE("* * * * * * * * * processIncomingCMD * * * * * * * * * * ");

	// jbf 20200728
	if(!ECRClient::instance()->isCablePlugged()) {
		*reconnect = true;
		return NULL;
	}

	if(!ECRClient::instance()->isDataAvailable(50)) return NULL;

	result = ECRClient::instance()->receive(0);
	// >>->> LOGF_TRACE("RECEIVE result = %d", result);

	if (result!=0) {
		*reconnect = true;
		return NULL;
	}

	msg = new ECRMessage(td);

	errorCode = msg->receiveRequest(ECRClient::instance()->getData());

	if(errorCode == 1) {
		result = ECRClient::instance()->sendByte("\x06");
		LOGF_TRACE("COMMAND TYPE = %d", td->commandType);
		return msg;
	}
	else {
		ECRClient::instance()->sendByte("\x15");
		delete msg;
		return NULL;
	}

}
