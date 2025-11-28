// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskEndTransaction.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskEndTransaction::~TaskEndTransaction() {}

TaskEndTransaction::TASK_RESULT TaskEndTransaction::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	return SUCCESS;
}
