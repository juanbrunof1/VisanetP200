/*
 * TaskAskRange.cpp
 *
 *  Created on: 30 nov. 2017
 *      Author: RaudiS1
 */

#include "TaskAskRange.h"

// precompiled header
#include <UI/WaitView.h>
#include <log/liblog.h>
// related header --------------------------------------------------------------------------------------
#include <cstdlib>
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../Utils/String.h"

TaskAskRange::TaskAskRange(std::string varName, std::string bodyTitle, std::string selectPrefix)
						: TaskAsk(varName, bodyTitle),selectPrefix(selectPrefix) {


}

TaskAskRange::~TaskAskRange() {

}

TaskAskRange::TASK_RESULT TaskAskRange::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= EXIT;
	int res;
	std::vector<std::string> options = String::split(context->getDictionary()->getToken("range_" + this->selectPrefix + "_options"), '|');
	for(std::vector<std::string>::iterator optionIter = options.begin(); optionIter != options.end(); optionIter++){
		view.addOption(*optionIter);
		LOGF_TRACE("OPTIONS %s", (*optionIter).c_str());
	}
	view.setActiveOption(value);
	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(this->bodyTitle);
	view.setInputTimeOut();

	while (result == EXIT) {
		switch (res = view.show()) {
			case core::BaseView::CANCEL:
				result = CANCEL;
				break;
			case core::BaseView::TIMEOUT:
				result = TIMEOUT;
				break;
			case core::BaseView::ERROR:
				result = FAILURE;
				break;
			case core::BaseView::OK:
				result = SUCCESS;
				break;
		}

		if (result == SUCCESS) {
			std::string varValue = view.getOption();
			if (!varValue.empty()) {
				td->setTextVar(varName, varValue);
			}
		}
	}

	return result;

}


TaskAskRange* TaskAskRange::setInputValue(std::string value){
	this->value = value;
	return this;
}

