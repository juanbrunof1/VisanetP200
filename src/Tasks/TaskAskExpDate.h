#ifndef SRC_TASKS_ASKEXPDATE_H_INCLUDED
#define SRC_TASKS_ASKEXPDATE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskAskExpDate : public core::Task {
	public:
		TaskAskExpDate() : core::Task("AskExpDate") {};
		~TaskAskExpDate();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
