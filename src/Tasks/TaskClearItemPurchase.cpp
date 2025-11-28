// precompiled header
#include <Application/Task.h>
// related header --------------------------------------------------------------------------------------
#include "TaskClearItemPurchase.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

#include "../TransactionData.h"

TaskClearItemPurchase::TaskClearItemPurchase() : core::Task("ClearItemPurchase"){
}

TaskClearItemPurchase::~TaskClearItemPurchase() {
}

TaskClearItemPurchase::TASK_RESULT TaskClearItemPurchase::execute(core::Context* context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	td->resetPurchaseItem();
	return SUCCESS;
}
