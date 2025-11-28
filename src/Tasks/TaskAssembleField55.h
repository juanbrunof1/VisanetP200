#ifndef SRC_TASKS_AssembleField55_H_INCLUDED
#define SRC_TASKS_AssembleField55_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskAssembleField55 : public core::Task {
	public:
		TaskAssembleField55() : core::Task("AssembleField55") {};
		~TaskAssembleField55();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
