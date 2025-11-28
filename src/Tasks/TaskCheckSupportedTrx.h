#ifndef SRC_TASKS_CHECKSUPPORTEDTRX_H_INCLUDED
#define SRC_TASKS_CHECKSUPPORTEDTRX_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskCheckSupportedTrx : public core::Task {
	public:
		TaskCheckSupportedTrx() : core::Task("CheckSupportedTrx") {};
		~TaskCheckSupportedTrx();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
