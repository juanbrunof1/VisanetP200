// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAskExpDate.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/InputView.h"

TaskAskExpDate::~TaskAskExpDate() {}

TaskAskExpDate::TASK_RESULT TaskAskExpDate::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table=NULL;
	char sqlQuery[200];
	InputView view;
	TASK_RESULT result=FAILURE;
	std::string expDate;

	LOGF_TRACE("MONTO = %s", td->baseAmount.c_str());
	if(td->entryMode!=td->ENTRY_MODE_MANUAL) return(SUCCESS);

	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setInputType(InputView::DATE);
	view.setBodyTitle(context->getDictionary()->getToken("enter_exp_date"));
	view.setPlaceHolder("YY/MM");
	view.setInputText("");
	view.setInputMaxLen(4);
	view.setInputMaskChar(0);
	view.setInputMask("**/**");
	view.setAllowedChars("0123456789");

	int tout = 10;

	LOGF_TRACE("TOUT de Enter Data: %s === %d", td->getTextVar("CFO_REQUEST_P7").c_str(),(int)td->getTextVar("CFO_REQUEST_P7").c_str()[0]);
	tout = (int)td->getTextVar("CFO_REQUEST_P7").c_str()[0];

	view.setInputTimeOut((unsigned char)tout);

	while(1) {
		switch(view.show()) {
			case core::BaseView::CANCEL:
				td->setIntVar("codeStatus",0x03);
				result = CANCEL;
				goto End;
			case core::BaseView::TIMEOUT:
				td->setIntVar("codeStatus",0x99);
				result = TIMEOUT;
				goto End;
			case core::BaseView::ERROR:
				td->setIntVar("codeStatus",0x00);
				result = FAILURE;
				goto End;
		}

		expDate = view.getVarValue("input_field");
		break;
	}

	strcpy(td->card_exp_date, expDate.c_str());
	td->setIntVar("codeStatus",0x00);
	result = SUCCESS;

End:
	if(table) delete table;

	return result;
}
