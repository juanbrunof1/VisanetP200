#ifndef SRC_TASKS_CHECKLUHN_H_INCLUDED
#define SRC_TASKS_CHECKLUHN_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskCheckLuhn : public core::Task {
	public:
		TaskCheckLuhn() : core::Task("CheckLuhn") {};
		~TaskCheckLuhn();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
