// precompiled header
#include <UI/WaitView.h>
#include <log/liblog.h>
// related header --------------------------------------------------------------------------------------
#include "TaskAskSelect.h"
#include <cstdlib>
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskAskSelect::TaskAskSelect(std::string varName, std::string bodyTitle, std::string selectPrefix)
						: TaskAsk(varName, bodyTitle),selectPrefix(selectPrefix) {


}

TaskAskSelect::~TaskAskSelect() {

}

TaskAskSelect::TASK_RESULT TaskAskSelect::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= EXIT;
	int res;

	view.addSelectOption( 1, context->getDictionary()->getToken("select_" + this->selectPrefix + "_option1"));
	view.addSelectOption( 2, context->getDictionary()->getToken("select_" + this->selectPrefix + "_option2"));
	view.setSelectType( value == "1" ? SelectInputView::TRUE:  SelectInputView::FALSE);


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
			std::string varValue = static_cast<unsigned int>(view.getSelectType()) == 1 ? "1" : "0";
			if (!varValue.empty()) {
				td->setTextVar(varName, varValue);
			}
		}
	}

	return result;

}


TaskAskSelect* TaskAskSelect::setInputValue(std::string value){
	this->value = value;
	return this;
}

