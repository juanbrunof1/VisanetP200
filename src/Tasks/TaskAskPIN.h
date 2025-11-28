#ifndef SRC_TASKS_ASKPIN_H_INCLUDED
#define SRC_TASKS_ASKPIN_H_INCLUDED

// precompiled header
#include <Application/Task.h>
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskAskPIN : public core::Task {
	public:
		TaskAskPIN() : core::Task("AskPIN") {};
		~TaskAskPIN();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
