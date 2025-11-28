// precompiled header
#include <Application/Task.h>
#include <UI/WaitView.h>
#include <log/liblog.h>
// related header --------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/ValueScrollListView.h"
#include <utility>
#include <sstream>
#include <cstdlib>
#include "TaskListEditable.h"
#include "../Model/StandardModel.h"
#include "TaskAskInteger.h"
#include "TaskAskMask.h"
#include "TaskAskSelect.h"
#include "TaskAskRange.h"

#include "TaskAskNumber6.h"

#include <unistd.h>  //pgc 22May21

using core::BaseView;
using std::string;

TaskListEditable::TaskListEditable() : core::Task("ListEditable"){
	model = NULL;
}

TaskListEditable::~TaskListEditable() {
	std::vector<TaskAsk*>::iterator it = anchoredTasks.begin();
	while(it != anchoredTasks.end()){
		delete *it;
		it = anchoredTasks.erase(it);
	}
	std::vector<TaskAsk*>().swap(anchoredTasks);
	delete model;
	model = NULL;
}



TaskListEditable::TASK_RESULT TaskListEditable::execute(core::Context* context) {

	core::Table* table=NULL;
	ValueScrollListView view;
	core::WaitView waitView;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= EXIT;
	std::stringstream sqlQuery;
	int res;


	// Fill Data Into Model
	this->model->fill(context);

	//unsigned int kLast = this->model->getRowCount(); // jbf TESTING

	if( this->model->getRowCount()){
		for(unsigned int i = 0; i < this->model->getRowCount(); i++){
			//LOGF_TRACE("i = %d, kLast = %d", i, kLast); // jbf TESTING
			StandardItem currentItem = this->model->getRow(i);
			view.addSelectOption(currentItem.name, i + 1 , currentItem.type == StandardItem::PASSWORD ? std::string(PASSWORD_SIZE, '#') : currentItem.value);
			//view.addSelectOption(currentItem.name, i + 1 , currentItem.type == StandardItem::PASSWORD ? std::string(currentItem.value.size(), '#') : currentItem.value);

			std::string title = context->getDictionary()->getToken("enter_" + currentItem.name);

			switch (currentItem.type) {
				case StandardItem::TEXT:
					this->addAnchoredTask(new TaskAskNumber6(currentItem.name, title));
					//this->addAnchoredTask(new TaskAskInteger(currentItem.name, title));
					break;
				case StandardItem::NUMERIC:
					//LOGF_TRACE("StandardItem::NUMERIC, name %s, title %s", currentItem.name, title); // jbf TESTING
					this->addAnchoredTask(new TaskAskInteger(currentItem.name, title));
					break;
				case StandardItem::PIN:
					break;
				case StandardItem::MASKED:
					break;
				case StandardItem::PASSWORD:
					this->addAnchoredTask(new TaskAskMask(currentItem.name, title, TaskAskMask::PASSWORD));
					break;
				case StandardItem::SELECT:
					this->addAnchoredTask(new TaskAskSelect(currentItem.name, title, "enable_disable"));
					break;
				case StandardItem::RANGE:
					this->addAnchoredTask(new TaskAskRange(currentItem.name, title, "volume"));
					break;
			}
		}
	}


	// Set Menu Option In View //
	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(context->getCurrentWorkflowName());


	while(result == EXIT) {
			switch( (res = view.show()) ) {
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
				result = SUCCESS;
				break;
			}

			// Anchored Task Wait To Call //
			if(result != SUCCESS){
				if(res >= 1 && res <= anchoredTasks.size()){
					TaskAsk* anchoredTask = anchoredTasks.at(res - 1);
					//LOGF_TRACE("res = %d, text = %s", res, view.getSelectOptionValue(res)); // jbf TESTING
					TaskListEditable::TASK_RESULT anchoredResult = anchoredTask->setInputValue(view.getSelectOptionValue(res))
															 ->execute(context);
					if (anchoredResult == SUCCESS) {
						//LOGF_TRACE("anchoredResult == SUCCESS"); // jbf TESTING
						std::string value = td->getTextVar(anchoredTask->getVarName());
						StandardItem updateModel = model->getRow(res - 1);
						updateModel.value = value;
						view.update(res, updateModel.type == StandardItem::PASSWORD ? std::string (PASSWORD_SIZE, '#') : value);
						//view.update(res, updateModel.type == StandardItem::PASSWORD ? std::string (value.size(), '#') : value);
						model->updateRow(res - 1, updateModel);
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

	releaseData(context);
	return result;
}

TaskListEditable* TaskListEditable::addModel(StandardModel* model){
	this->model = model;
	return this;
}

void TaskListEditable::addAnchoredTask(TaskAsk* task) {
	this->anchoredTasks.push_back(task);
}

TaskListEditable::TASK_RESULT TaskListEditable::saveData(core::Context *context) {
	return model->save(context) ? SUCCESS : FAILURE;
}

void TaskListEditable::releaseData(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	for(std::vector<TaskAsk*>::const_iterator it = anchoredTasks.begin(); it != anchoredTasks.end(); it++){
		td->removeTextVar((*it)->getVarName());
	}
}
