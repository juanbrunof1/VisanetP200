#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskInitTimer.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../Utils/Info.h"


TaskInitTimer::TaskInitTimer(): core::Task("InitTimer") {

}

TaskInitTimer::~TaskInitTimer() {
}


TaskInitTimer::TASK_RESULT TaskInitTimer::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	td->timer.startTime = DateTime::getCurrentMilliSeconds();
	return SUCCESS;
}
