// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskGoOnline_DM.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

TaskGoOnline_DM::~TaskGoOnline_DM() {}

TaskGoOnline_DM::TASK_RESULT TaskGoOnline_DM::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result;
	core::EMVManager:: EMV_RESULT emvResult;
	bool isDemoMode = dbHelpers::isDemoMode(context->getParamsDB());

	if(isDemoMode && (td->entryMode==td->ENTRY_MODE_CHIP || td->entryMode==td->ENTRY_MODE_CTLS)) return(SUCCESS);

	if(td->entryMode!=td->ENTRY_MODE_CHIP && td->entryMode!=td->ENTRY_MODE_CTLS) this->jumpToTask="";
	if(td->emvTrxStatus!=td->TRX_STATUS_APPROVED_OFFLINE) this->jumpToTask="";


	return SUCCESS;
}
