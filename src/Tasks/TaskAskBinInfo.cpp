// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAskBinInfo.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

#include <log/liblog.h>

TaskAskBinInfo::TaskAskBinInfo(std::string varName, std::string bodyTitle)
						: TaskAsk(varName, bodyTitle),presicion(0) {

}

TaskAskBinInfo::~TaskAskBinInfo() {

}

TaskAskBinInfo::TASK_RESULT TaskAskBinInfo::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= EXIT;
	int result2= 0;
	


	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(this->bodyTitle);
	view.setInputType(InputViewBinInfo::TEXT);
	view.setNumberPrecision(this->presicion);
	view.setInputMaxLen(6);
	view.setInputTimeOut();
	view.setAllowedChars("0123456789");
	view.setReadOnly(true);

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
		LOGF_TRACE("ResultBin:     %d",result2);

		if (result == SUCCESS) {
			std::string varValue = view.getVarValue("input_field")+"|"+view.getVarValue("input_field2")+"|"+view.getVarValue("input_field3");
			if (atol(varValue.c_str()) >= 0) { //!=0
					LOGF_TRACE("TaskAskBinInfo     varName = %s, varValue = %s", varName.c_str(), varValue.c_str());
					td->setTextVar(varName, varValue);
					result = SUCCESS;
			}
		}


	}
	
	return result;

}

TaskAskBinInfo* TaskAskBinInfo::setInputValue(std::string text){
	LOGF_TRACE("TaskAskBinInfo     text = %s", text.c_str());
	view.setInputText(text);
	return this;
}
