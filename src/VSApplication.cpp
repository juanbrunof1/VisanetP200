/*
 * VSApplication.cpp
 *
 *  Created on: 30/5/2017
 *      Author: RaudiS1
 */

#include "pch.h"
#include "VSApplication.h"
////////////////////////////
#include <log/liblog.h>
#include <sysinfo/sysbar.h>
#include <sysinfo/sysbeep.h>
#include <sysinfo/sysinfo.h>
////////////////////////////
#include "Thread/Thread.h"
#include <Application/Task.h>
#include <UI/AlertView.h>
#include <UI/ScrollListView.h>
#include <UI/SplashView.h>
#include <Utils/utils.h>
#include <Application/Context.h>
#include <Application/dictionary.h>
#include <EMV/EMVManager.h>
#include <Application/events.h>
#include <Application/error.h>
////////////////////////////
#include "Comm/ECR.h"
#include "Comm/ECRClient.h"
#include "Comm/ECRMessage.h"

using namespace core;
using namespace vfigui;

VSApplication *VSApplication::s_instance = 0;

VSApplication::VSApplication(std::string appName): Application(appName), result(-1) {
	// TODO Auto-generated constructor stub
	ECRClient::instance()->init();
}

VSApplication::~VSApplication() {
	// TODO Auto-generated destructor stub
}

void VSApplication::start(){
	waitForEvents();
}
void VSApplication::waitForEvents(){

	int timeout = -2000;//1000 da problemas;
	ECRCode ecrCodeResponse;
	int result;
	ECRMessage* msg;


	for(;;){
			//ECRClient::instance()->connect();

			while(!ECRClient::instance()->isConnected()) {
				ECRClient::instance()->connect();
			}
			//if(!ECRClient::instance()->isConnected()){
			//	continue;
			//}

			// mutex lock
			// escribir en algun lado cuando sea OK
			// sobreescribir result


				TransactionData* td = (TransactionData *)context->transactionData;
				int errorCode;
				td->commandType = CMD_NO_COMMAND;
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>ESPERANDO RECIBIR ...");


				result = ECRClient::instance()->receive(timeout);
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>RECIBIDO");

				if( result == core::CommWrapper::SUCCESS) {


					// RECEIVE
					LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>RESULT SUCCESSS ");

					msg = new ECRMessage(td);

					pthread_mutex_lock(&Thread::mutex);

					LOGF_TRACE("ENVIANDO condition_var");
					pthread_cond_signal( &Thread::condition_var );

					LOGF_TRACE("RECEIVE REQUEST 	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
					errorCode = msg->receiveRequest(ECRClient::instance()->getData());


					if(errorCode == 1){ //ECR_CONTINUE
						LOGF_TRACE("ENVIANDO SENNAL DE PROCESAR  WORKFLOW >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");

						ECRClient::instance()->sendByte("\x06");


						LOGF_TRACE("ESPERANDO PARA ENVIAR COMANDO >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> %d", td->commandType);
						pthread_cond_wait( &Thread::condition_send, &Thread::mutex );

						// CONTINUE
						if( td->commandType ){
							// SEND

							LOGF_TRACE("LLEGO condition_send");
							int resultSend = ECRClient::instance()->send(msg->sendResponse(td));
							LOGF_TRACE("RESULT DEL ENVIO	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>  %d", resultSend);
						}
						else {
							LOGF_TRACE("ENVIANDO ERROR	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> %d", td->commandType);
							ECRClient::instance()->sendByte("\x15");
						}
					}
					else {
						LOGF_TRACE("ENVIANDO ERROR	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
						ECRClient::instance()->sendByte("\x15");
					}


					pthread_mutex_unlock(&Thread::mutex);

					delete msg;

				}

			// mutex unlock
			//ECRClient::instance()->disconnect();
			ECRClient::instance()->flush();

			if(td->commandType!=CMD_PURCHASE_ITEM ) {
				sleep(50);
				LOGF_TRACE("DISCONNECTED  %d", td->commandType);
				ECRClient::instance()->disconnect();
			}

		}

}

void VSApplication::setTransactionData(void* transactionData) {
	this->context->transactionData = transactionData;
}


void* VSApplication::getTransactionData(){
	return this->context->transactionData;
}
//######################################################################################################
// WORKFLOWS
//######################################################################################################

VSApplication::APP_RESULT VSApplication::executeWorkflow(Workflow *wf) {
	TransactionData * td = ((TransactionData *)context->transactionData);
	//uiInvokeCancel(td->idleScreenID);
	LOGF_TRACE("EXECUTING WF %d", wf->getID());
	td->isCommandProcessed = Application::runWorkflow(wf, this->context->transactionData) == SUCCESS;
	// AFTER RUNWORKFLOW RESTORE DATABASE
	//this->context->getDictionary()->setToken("core_task_failed","OPERACION FALLIDA");
	return SUCCESS;
}

int VSApplication::getEntryMode(){
	return ((TransactionData *)context->transactionData)->entryMode;
}

bool VSApplication::isCommandProcessed(){
	return ((TransactionData *)context->transactionData)->isCommandProcessed;
}

int VSApplication::resultByEvents(){
	return ((TransactionData *)context->transactionData)->commandType;
}

void VSApplication::setBeepVolume(int volume){
	this->buzzerVolume = volume;
}

//jbf 20200618 ------------------------------------------
/*
void VSApplication::setTimeReboot(int timeRb){
	this->timeReboot = timeRb;
}

int VSApplication::getTimeReboot(){
	return this->timeReboot;
}
*/

/*
void VSApplication::setLocalTimeReboot(int timeRb){
	this->localTimeReboot = timeRb;
}

int VSApplication::getLocalTimeReboot(){
	return this->localTimeReboot;
}
*/

void VSApplication::setLocalTimeR(std::string s1) {
	this->szLocalTimeReboot = s1;
}

std::string VSApplication::getLocalTimeR() {
	return this->szLocalTimeReboot;
}

//-------------------------------------------------------

void VSApplication::setName(std::string name){
	this->name = name;
}

int VSApplication::getBeepVolume(){
	return this->buzzerVolume;
}

bool VSApplication::goToHomeDSP(){
	return ((TransactionData *)context->transactionData)->goToHomeDSP;
}
