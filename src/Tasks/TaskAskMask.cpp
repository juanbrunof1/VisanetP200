// related header --------------------------------------------------------------------------------------
#include "TaskAskMask.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskAskMask::TaskAskMask(std::string varName, std::string bodyTitle,  ASK_INPUT_TYPE inputType)
						: TaskAsk(varName,bodyTitle ),inputType(inputType) {

	view.setInputType(static_cast<InputView::InputTypes>(inputType));
	this->inputType = inputType;

	if (inputType==PASSWORD) {
		view.setInputMinLen(PASSWORD_SIZE);
		view.setInputMaxLen(PASSWORD_SIZE);
	} else {
		view.setInputMaxLen(16);
	}
	view.setAllowedChars("0123456789");
}

TaskAskMask::~TaskAskMask() {
}

TaskAskMask::TASK_RESULT TaskAskMask::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

	TASK_RESULT result= EXIT;


	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(this->bodyTitle);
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
			if (!varValue.empty()) {
				if (IsValidValue(varValue.c_str())) { // TODO : Create Method For Validate Entry By Type
					td->setTextVar(varName, varValue);
					result = SUCCESS;
				}
				else {
					result = EXIT;
				}
			}
			else {
				result = EXIT;
			}
		}
	}

	return result;


}

TaskAskMask* TaskAskMask::setInputMask(std::string mask) {
	view.setInputMask(mask);
	return this;
}

TaskAskMask* TaskAskMask::setNumberPrecision(unsigned char presicion) {
	view.setNumberPrecision(presicion);
	return this;
}

TaskAskMask* TaskAskMask::setInputMinLen(unsigned char len) {
	view.setInputMinLen(len);
	return this;
}

TaskAskMask* TaskAskMask::setInputMaxLen(unsigned char len) {
	view.setInputMaxLen(len);
	return this;
}

TaskAskMask* TaskAskMask::setAllowedChars(std::string allowed) {
	view.setAllowedChars(allowed);
	return this;
}

TaskAskMask* TaskAskMask::setInputValue(std::string text){
	view.setInputText(text);
	return this;
}

bool TaskAskMask::IsValidValue(std::string inputValue) {
	bool result = true;

	if (this->inputType==PASSWORD) {
		result = (inputValue.size()==PASSWORD_SIZE)?true:false;
	}
	return result;
}
