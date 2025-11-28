// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAskStr.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskAskStr::TaskAskStr(std::string varName, std::string bodyTitle)
						: TaskAsk(varName, bodyTitle),presicion(0) {

}

TaskAskStr::~TaskAskStr() {

}

TaskAskStr::TASK_RESULT TaskAskStr::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= EXIT;


	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(this->bodyTitle);
	view.setInputType(InputView::TEXT);
	view.setNumberPrecision(this->presicion);
	view.setInputMaxLen(16);
	view.setInputTimeOut();
	view.setAllowedChars("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");

	while (result == EXIT) {
		switch (view.show()) {
			case CANCEL:
				result = CANCEL;
				break;
			case TIMEOUT:
				result = TIMEOUT;
				break;
			case FAILURE:
				result = FAILURE;
				break;
			case core::BaseView::OK:
				result = SUCCESS;
				break;
		}

		/*
		if (result == SUCCESS) {
			std::string varValue = view.getVarValue("input_field");
			if (atol(varValue.c_str()) >= 0) { //!=0
				td->setTextVar(varName, varValue);
				result = SUCCESS;
			}
		}
		*/
		
		if (result == SUCCESS) {
			std::string varValue = view.getVarValue("input_field");
			if (atol(varValue.c_str()) >= 0) { //!=0
				int tHora = -1;
				int tMin = -1;
				int tSeg = -1;
				int valueLen = varValue.length();
				
				if (valueLen == 6) {
					std::string tStrHora = varValue.substr(0, 2);
					std::string tStrMin = varValue.substr(2, 2);
					std::string tStrSeg = varValue.substr(4, 2);
					tHora = atol(tStrHora.c_str());			
					tMin = atol(tStrMin.c_str());	
					tSeg = atol(tStrSeg.c_str());
					if ( ((tHora >= 0) && (tHora < 24)) &&
						 ((tMin  >= 0) && (tMin  < 60)) &&
						 ((tSeg  >= 0) && (tSeg  < 60)) ) {
						td->setTextVar(varName, varValue);
						result = SUCCESS;
					}
				}
			}
		}


	}

	return result;

}

TaskAskStr* TaskAskStr::setInputValue(std::string text){
	view.setInputText(text);
	return this;
}
