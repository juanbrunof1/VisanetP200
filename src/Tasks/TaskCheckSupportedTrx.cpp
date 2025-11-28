// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskCheckSupportedTrx.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskCheckSupportedTrx::~TaskCheckSupportedTrx() {}


/**
 * @brief Perform any additional validations before proceeding.
 * @pre Card's properties, entry mode and current trx are already loaded.
 * @param context
 * @return
 */
TaskCheckSupportedTrx::TASK_RESULT TaskCheckSupportedTrx::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	char sqlQuery[200];
	core::Table *table = NULL;
	TASK_RESULT result = FAILURE;

	if(td->trxType==TransactionData::TRX_TYPE_SALE_OFFLINE && td->entryMode==TransactionData::ENTRY_MODE_CHIP) {
		core::Error::setDescription(context->getDictionary()->getToken("trx_not_supported"));
		goto End;
	}

	sprintf(sqlQuery, "select * from ISO8583 where recID = %d", td->recID_ISO8583);
	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	if(atoi(table->getCurrentRow()->getFieldValue("calculateMAC").c_str())!=0) {
		//if(context->getSecManager()->selectHost(1)!=core::SecurityManager::SUCCESS) return FAILURE;
		//context->getSecManager()->selectKey(1);

		if(context->getSecManager()->checkMasterKey(0,0)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("mk_not_found"));
			goto End;
		}
		if(context->getSecManager()->checkMACKey(0,0)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("mackey_not_found"));
			goto End;
		}
	}


	result = SUCCESS;
End:
	if(table!=NULL) delete table;
	return result;

}
