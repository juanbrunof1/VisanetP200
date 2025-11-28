#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskCheckTimer.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../Utils/Info.h"


TaskCheckTimer::TaskCheckTimer(): core::Task("CheckTimer") {

}

TaskCheckTimer::~TaskCheckTimer() {
}


TaskCheckTimer::TASK_RESULT TaskCheckTimer::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result = EXIT;
	long currentTime = DateTime::getCurrentMilliSeconds();
	td->timer.elapsedMilliSeconds =  currentTime - td->timer.startTime;
	//LOGF_TRACE("td->timer.elapsedMilliSeconds = %d", td->timer.elapsedMilliSeconds);
	td->timer.remainingMilliSeconds = td->timer.fullMilliSeconds - td->timer.elapsedMilliSeconds;
	//LOGF_TRACE("td->timer.fullMilliSeconds = %d", td->timer.fullMilliSeconds);
	//LOGF_TRACE("td->timer.remainingMilliSeconds = %d", td->timer.remainingMilliSeconds);
	result = (td->timer.elapsedMilliSeconds > td->timer.fullMilliSeconds) ? TIMEOUT : SUCCESS;
	//LOGF_TRACE("result = %d", result);
	return result;
}
