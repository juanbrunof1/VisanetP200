#ifndef SRC_TASKS_CLOSEMVSESSION_H_INCLUDED
#define SRC_TASKS_CLOSEMVSESSION_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskCloseEMVSession : public core::Task {
	public:
		TaskCloseEMVSession() : core::Task("CloseEMVSession") {};
		~TaskCloseEMVSession();
		TASK_RESULT execute(core::Context *context);
	private:
};
#endif
