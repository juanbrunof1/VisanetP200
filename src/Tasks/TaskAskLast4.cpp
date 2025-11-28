// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAskLast4.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/InputView.h"

TaskAskLast4::~TaskAskLast4() {}

TaskAskLast4::TASK_RESULT TaskAskLast4::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table=NULL;
	char sqlQuery[200];
	InputView view;
	TASK_RESULT result=FAILURE;
	std::string last4;
	std::string PAN;
	int tout = 10;


	if(td->entryMode!=td->ENTRY_MODE_MSR) return(SUCCESS);

	sprintf(sqlQuery, "select * from issuers \
					   where issuers.recID = %d", td->recID_Issuers);


	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	if(atoi(table->getCurrentRow()->getFieldValue("AskLast4").c_str())==0) {
		result = SUCCESS;
		goto End;
	}

	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(context->getDictionary()->getToken("enter_last4"));
	view.setBodyMessage(" ");
	view.setInputType(InputView::TEXT);
	view.setInputMaxLen(4);
	view.setAllowedChars("0123456789");


		LOGF_TRACE("TOUT de Enter Data: %s === %d", td->getTextVar("CFO_REQUEST_P7").c_str(),(int)td->getTextVar("CFO_REQUEST_P7").c_str()[0]);
		tout = (int)td->getTextVar("CFO_REQUEST_P7").c_str()[0];

	view.setInputTimeOut((unsigned char)tout);


	LOGF_TRACE("Antes del while");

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

		last4 = view.getVarValue("input_field");
		if(last4.size()!=4) continue;

		PAN = td->card_pan;
		if(PAN.substr(PAN.size()-4, 4).compare(last4)!=0) {
			//context->getDictionary()->setToken("core_task_failed","TARJETA INVALIDA");
			core::Error::setDescription("TARJETA INVALIDA");
			/*10 Error en validación con últimos 4 dígitos*/
			td->setIntVar("codeStatus",0x10);
			result = FAILURE;
			goto End;
		}

		break;
	}

	LOGF_TRACE("Salio del While");
	result = SUCCESS;

End:
	if(table) delete table;
	return result;
}
