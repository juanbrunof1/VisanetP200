#ifndef SRC_TASKS_CHECKEXPDATE_H_INCLUDED
#define SRC_TASKS_CHECKEXPDATE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskCheckExpDate : public core::Task {
	public:
		TaskCheckExpDate() : core::Task("CheckExpDate") {};
		~TaskCheckExpDate();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
