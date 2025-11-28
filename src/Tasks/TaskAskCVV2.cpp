// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAskCVV2.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/InputView.h"


TaskAskCVV2::~TaskAskCVV2() {}

TaskAskCVV2::TASK_RESULT TaskAskCVV2::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table=NULL;
	char sqlQuery[200];
	InputView view;
	TASK_RESULT result=FAILURE;
	unsigned char lenCVV;
	int tout = 10;

	LOGF_TRACE("Antes TaskAskCVV2");

	if(td->entryMode!=td->ENTRY_MODE_MSR) return(SUCCESS);

	sprintf(sqlQuery, "select * from issuers \
					   where issuers.recID = %d", td->recID_Issuers);


	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	if(atoi(table->getCurrentRow()->getFieldValue("cvv").c_str())!=ASK_ALWAYS) {
		result = SUCCESS;
		goto End;
	}
	lenCVV = atoi(table->getCurrentRow()->getFieldValue("cvvSize").c_str());


	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(context->getDictionary()->getToken("enter_cvv2"));
	view.setBodyMessage(" ");
	view.setInputType(InputView::PASSWORD);
	view.setInputMaxLen(lenCVV);
	view.setAllowedChars("0123456789");

	LOGF_TRACE("TOUT de Enter Data: %s === %d", td->getTextVar("CFO_REQUEST_P7").c_str(),(int)td->getTextVar("CFO_REQUEST_P7").c_str()[0]);
	tout = (int)td->getTextVar("CFO_REQUEST_P7").c_str()[0];

	view.setInputTimeOut((unsigned char)tout);

	while(1) {
		switch(view.show()) {
			case core::BaseView::CANCEL:
				result = CANCEL;
				goto End;
			case core::BaseView::TIMEOUT:
				result = TIMEOUT;
				goto End;
			case core::BaseView::ERROR:
				result = FAILURE;
				goto End;
		}

		td->CVV2 = view.getVarValue("input_field");
		if(td->CVV2.size()!=lenCVV) continue;
		LOGF_TRACE("CVV2 = %s", td->CVV2.c_str());
		break;
	}

	result = SUCCESS;
	/*00 Sin error*/
	td->setIntVar("codeStatus",0x00);

End:
	if(table) delete table;
	return result;
}
