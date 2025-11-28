// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAskPIN.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/PinInputView.h"

TaskAskPIN::~TaskAskPIN() {}

TaskAskPIN::TASK_RESULT TaskAskPIN::execute(core::Context *context) {


	LOGF_TRACE("EXECUTING TASK ASKPIN");
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	PinInputView view;
	TASK_RESULT result=EXIT;
	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle("Titulo");
	view.setBodyMessage("Entre Los 4 Dígitos");
	int res;

	while(result == EXIT) {
			switch( (res = view.show()) ) {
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
		}

	return result;



	/*TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table=NULL;
	char sqlQuery[200];
	TASK_RESULT res = FAILURE;
	core::SecurityManager::SECURITY_RESULT result;
	std::string encryptedPinBlock;
	bool forcePIN = false;
	bool ctlsPIN = false;

	if(td->entryMode==TransactionData::ENTRY_MODE_CHIP) return SUCCESS;

	if(td->entryMode==TransactionData::ENTRY_MODE_CTLS) {
		ctlsPIN = context->getEmvCtlsManager()->isOnlinePINRequired();
	}

	sprintf(sqlQuery, "select * from CARDRANGES where recid=%d", td->recID_CardRanges);
	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;
	forcePIN = atoi(table->getCurrentRow()->getFieldValue("forcePIN").c_str());

	if(!(td->card_svc[2]=='0' || td->card_svc[2]=='5' || td->card_svc[2]=='6' || td->card_svc[2]=='7' || forcePIN || ctlsPIN)) {
		res = SUCCESS;
		goto End;
	}

	result = context->getSecManager()->enterAndEncryptPIN(	"PinInputView.html",
															context->getCurrentWorkflowName(),
															context->getDictionary()->getToken("core_enter_pin"),
															td->card_pan,
															core::SecurityManager::PIN_ENTRY_MANDATORY,
															4,
															12,
															encryptedPinBlock);
	switch(result) {
		case core::SecurityManager::PINBYPASS:
		case core::SecurityManager::SUCCESS:
			break;
		case core::SecurityManager::CANCEL:
			res =  CANCEL;
			goto End;
		case core::SecurityManager::TIMEOUT:
			res = TIMEOUT;
			goto End;
		case core::SecurityManager::FAILURE:
			res = FAILURE;
			goto End;
	}

	td->setTextVar("F52", encryptedPinBlock);
	res = SUCCESS;

End:
	if(table) delete table;
	return res;*/
}
