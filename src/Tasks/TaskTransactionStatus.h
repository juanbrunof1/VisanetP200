#ifndef SRC_TASKS_TRANSACTIONSTATUS_H_INCLUDED
#define SRC_TASKS_TRANSACTIONSTATUS_H_INCLUDED


// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------


class TaskTransactionStatus : public core::Task {
	public:
		TaskTransactionStatus() : core::Task("OnlineTransactionStatus") {};
		~TaskTransactionStatus();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
