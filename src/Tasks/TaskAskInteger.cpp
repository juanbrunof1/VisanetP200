// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAskInteger.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskAskInteger::TaskAskInteger(std::string varName, std::string bodyTitle)
						: TaskAsk(varName, bodyTitle),presicion(0) {

}

TaskAskInteger::~TaskAskInteger() {

}

TaskAskInteger::TASK_RESULT TaskAskInteger::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= EXIT;


	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(this->bodyTitle);
	view.setInputType(InputView::NUMERIC);
	view.setNumberPrecision(this->presicion);
	view.setInputMaxLen(12);
	view.setInputTimeOut();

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

		if (result == SUCCESS) {
			std::string varValue = view.getVarValue("input_field");
			if (atol(varValue.c_str()) >= 0) { //!=0
				td->setTextVar(varName, varValue);
				result = SUCCESS;
			}
		}

	}

	return result;

}

TaskAskInteger* TaskAskInteger::setInputValue(std::string text){
	view.setInputText(text);
	return this;
}

