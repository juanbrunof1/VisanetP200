// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskGoHome.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../Thread/Thread.h"
TaskGoHome::~TaskGoHome() {}

TaskGoHome::TASK_RESULT TaskGoHome::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result = SUCCESS;
	view.show();
	return result;
}
