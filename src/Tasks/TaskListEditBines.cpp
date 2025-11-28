// precompiled header
#include <Application/Task.h>
#include <UI/WaitView.h>
#include <log/liblog.h>
// related header --------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/ValueScrollBinView.h"
#include <utility>
#include <sstream>
#include <cstdlib>

#include <string.h>
#include <cstdio> 
#include "TaskListEditBines.h"
#include "../Model/StandardBinModel.h"
#include "../UI/InputViewBinInfo.h"
#include "../UI/AlertViewTimeOut.h"
#include "../UI/YesNoMessageView.h"
#include "TaskAskInteger.h"
#include "TaskAskMask.h"
#include "TaskAskSelect.h"
#include "TaskAskRange.h"

#include "TaskAskNumber6.h"
#include "TaskAskBinInfo.h"
#include "TaskAskStr.h"

#include <unistd.h>  //pgc 22May21

using core::BaseView;
using std::string;

TaskListEditBines::TaskListEditBines() : core::Task("ListEditBines"){
	model = NULL;
}

TaskListEditBines::~TaskListEditBines() {
	std::vector<TaskAsk*>::iterator it = anchoredTasks.begin();
	while(it != anchoredTasks.end()){
		delete *it;
		it = anchoredTasks.erase(it);
	}
	std::vector<TaskAsk*>().swap(anchoredTasks);
	delete model;
	model = NULL;
}



TaskListEditBines::TASK_RESULT TaskListEditBines::execute(core::Context* context) {

	
	
	core::Table* table=NULL;
	ValueScrollBinView view;
	core::WaitView waitView;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= EXIT;
	std::stringstream sqlQuery;
	int res;

	
	char tmp[6];


	// Fill Data Into Model
	this->model->fill(context);

	//unsigned int kLast = this->model->getRowCount(); // jbf TESTING

	if( this->model->getRowCount()){
		for(unsigned int i = 0; i < this->model->getRowCount(); i++){
			//LOGF_TRACE("i = %d, kLast = %d", i, kLast); // jbf TESTING
			StandardBinItem currentItem = this->model->getRow(i);
			//view.addSelectOption(currentItem.name, i + 1 , currentItem.type == StandardBinItem::PASSWORD ? std::string(currentItem.value.size(), '#') : currentItem.value);
			//-view.addSelectOption(currentItem.binLo + " - " + currentItem.binHi, i + 1 , currentItem.issuer);
			view.addSelectOption("Bine ", i + 1, currentItem.binLo+"|"+currentItem.binHi+"|"+currentItem.issuer);

			//std::string title = context->getDictionary()->getToken("enter_" + currentItem.name);
			
			/*std::string title = "Bin Bajo";
			this->addAnchoredTask(new TaskAskNumber6(currentItem.binLo, title));
			title = "Bin Alto";
			this->addAnchoredTask(new TaskAskNumber6(currentItem.binHi, title));
			title = "Emisor";
			this->addAnchoredTask(new TaskAskStr(currentItem.issuer, title));*/


		}
	}


	// Set Menu Option In View //
	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(context->getCurrentWorkflowName());


	while(result == EXIT) {
		
			switch( ( res=view.show()) ) {
			case BaseView::CANCEL:
				result = CANCEL;

				break;
			case BaseView::TIMEOUT:
				result = TIMEOUT;

				break;
			case BaseView::ERROR:
				result = FAILURE;

				break;
			case BaseView::OK:
				result = ADD_BIN;
				break;
			case BaseView::SAVEBIN:
				result = SUCCESS;
				break;
			
			}
			LOGF_TRACE("result = %d   resBaseView = %d", result,res); // jbf TESTING
			sprintf(tmp, "%d", res);
		
			if (strstr(tmp, "-7") != NULL) {
				result = EXIT_DELBIN;
				
			}
			


			if (result==EXIT_DELBIN) {
				
				int resYesNo;
				
				std::string cadena="";
				cadena += tmp;
				LOGF_TRACE("reskey = %s", cadena.substr(2).c_str()); // jbf TESTING
				LOGF_TRACE("indice = %s", cadena.substr(2).c_str()); // jbf TESTING
				
				YesNoMessageView alertViewYN;
					/** SHOW ALERT VIEW YES OR NO **/
				alertViewYN.setTimeOut(30000);
				alertViewYN.setHeaderTitle("ADMINISTRACION");
				alertViewYN.setBodyTitle("CONFIRMA BORRAR BIN");
				alertViewYN.setBodyMessage("");
					
				switch( ( resYesNo=alertViewYN.show()) ) {
					case BaseView::CANCEL:
						result = EXIT;

						break;
					case BaseView::TIMEOUT:
						result = EXIT;

						break;
					case BaseView::ERROR:
						result = EXIT;

						break;
					case BaseView::YES:
						model->deleteRow(atoi(cadena.substr(2).c_str())-1);
						view.deleteOpcion(atoi(cadena.substr(2).c_str())-1);
						view.deleteVector();


	if( this->model->getRowCount()){
		for(unsigned int i = 0; i < this->model->getRowCount(); i++){
			//LOGF_TRACE("i = %d, kLast = %d", i, kLast); // jbf TESTING
			StandardBinItem currentItem = this->model->getRow(i);
			
			view.addSelectOption("Bine ", i + 1, currentItem.binLo+"|"+currentItem.binHi+"|"+currentItem.issuer);

		}
	}
						result = EXIT;
						break;
					case BaseView::NO:
						result = EXIT;
						break;
					
				}

			}
				
				// Call InputViewBinInfo Directly //
				
				if(result == ADD_BIN){
					
					TASK_RESULT resultViewBinInfo= EXIT;
					InputViewBinInfo viewBin;
					
					viewBin.setHeaderTitle(context->getCurrentWorkflowName());
					viewBin.setBodyTitle("Tabla de Bines");
					viewBin.setInputType(InputViewBinInfo::TEXT);
					viewBin.setNumberPrecision(0);
					viewBin.setInputMaxLen(6);
					viewBin.setInputTimeOut();
					viewBin.setAllowedChars("0123456789");
					viewBin.setReadOnly(false);
					viewBin.setInputText("");
					
					while (resultViewBinInfo == EXIT) {
					switch (viewBin.show()) {
						case CANCEL:
							resultViewBinInfo = CANCEL;
							result = EXIT;
							break;
						case TIMEOUT:
							resultViewBinInfo = TIMEOUT;
							result = EXIT;
							break;
						case FAILURE:
							resultViewBinInfo = FAILURE;
							result = EXIT;
							break;
						case core::BaseView::OK:
							resultViewBinInfo = SUCCESS;
							break;
					}
					LOGF_TRACE("ResultBin:     %d",resultViewBinInfo);

								if (resultViewBinInfo == SUCCESS) {
									
									
									if(viewBin.getVarValue("input_field").length()== 6 && viewBin.getVarValue("input_field2").length()== 6 && viewBin.getVarValue("input_field3").length()> 1){
										std::string varValue = viewBin.getVarValue("input_field")+"|"+viewBin.getVarValue("input_field2")+"|"+viewBin.getVarValue("input_field3");
										StandardBinItem updateModel;
										LOGF_TRACE("value=%s", varValue.c_str());
										
										std::size_t found=varValue.find('|');
										LOGF_TRACE("InputViewBinInfo     value = %s", varValue.c_str());
										
										if (found!=std::string::npos) {
											updateModel.binLo = varValue.substr(0,found);

									  
											std::size_t found2=varValue.substr(found+1).find('|');
											if (found2!=std::string::npos) {
												updateModel.binHi = varValue.substr(found+1,found2);
												LOGF_TRACE("InputViewBinInfo     value = %s", varValue.substr(found+1,found2).c_str());
												
												
												//-values["input_field3"] = value.substr(found2+8,value.length()-1);
												if (found+found2+1 < varValue.length()-1) {
													updateModel.issuer = varValue.substr(found+found2+2,varValue.length());
												}
												LOGF_TRACE("InputViewBinInfo     value = %s", varValue.substr(found+1,found2).c_str());
												//LOGF_TRACE("InputViewBinInfo     found at = %d,%d", found2+1,value.length()-1);
												model->addRow(updateModel); 
												view.addSelectOption("",this->model->getRowCount(),varValue);
												result = EXIT;
									  
											}    
										}
										
									}else{
										AlertViewTimeOut alertView;
										/** SHOW ALERT VIEW **/
									alertView.setTimeOut(1);
									alertView.setHeaderTitle("ADMINISTRACION");
									alertView.setBodyTitle("FORMATO ILEGAL");
									alertView.setHideButtons(false);
									alertView.show(AlertViewTimeOut::TYPE_ERROR);
									result = EXIT;
									}
									
								}
																
						}
						
					}
					
				
				if(result == SUCCESS){
								waitView.setHeaderTitle(context->getCurrentWorkflowName());
								waitView.setBodyTitle("SALVANDO CONFIGURACION");
								waitView.show();
								result = saveData(context);
								sleep(1);
								}
			
			}
			
									

	releaseData(context);
	return result;
			
		}


	


TaskListEditBines* TaskListEditBines::addModel(StandardBinModel* model){
	this->model = model;
	return this;
}

void TaskListEditBines::addAnchoredTask(TaskAsk* task) {
	this->anchoredTasks.push_back(task);
}

TaskListEditBines::TASK_RESULT TaskListEditBines::saveData(core::Context *context) {
	return model->save(context) ? SUCCESS : FAILURE;
}

void TaskListEditBines::releaseData(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	for(std::vector<TaskAsk*>::const_iterator it = anchoredTasks.begin(); it != anchoredTasks.end(); it++){
		td->removeTextVar((*it)->getVarName());
	}
}

