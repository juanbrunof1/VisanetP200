// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskSetDataEncKey.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include <Utils/utils.h>
TaskSetDataEncKey::~TaskSetDataEncKey() {}

/**
 * Generates the Data Encryption Key from the terminal serial number.
 * Different mechanisms may be used to generate it, this is just a reference.
 * @param context
 * @return
 */
TaskSetDataEncKey::TASK_RESULT TaskSetDataEncKey::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	std::string key;
	std::string serialNumber;
	int i=0;

	context->getSecManager()->selectHost(1);
	context->getSecManager()->selectKey(1);
	serialNumber = core::utils::getTerminalSerialNumber();
	while(i<32) {
		key.append(serialNumber);
		i+= serialNumber.size();
	}

	key = key.substr(0, 32);
	context->getSecManager()->updateDataEncKey((char*)key.c_str());

	return SUCCESS;
}
