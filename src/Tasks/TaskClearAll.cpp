// precompiled header
#include <Application/Task.h>
// related header --------------------------------------------------------------------------------------
#include "TaskClearAll.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

#include "../TransactionData.h"

TaskClearAll::TaskClearAll() : core::Task("TaskClearAll"){
}

TaskClearAll::~TaskClearAll() {
}

TaskClearAll::TASK_RESULT TaskClearAll::execute(core::Context* context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	td->resetAll();
	return SUCCESS;
}
