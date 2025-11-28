#ifndef SRC_TASKS_BRANDING_H_INCLUDED
#define SRC_TASKS_BRANDING_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskBranding : public core::Task {
	public:
		TaskBranding() : core::Task("CloseEMVSession") {};
		~TaskBranding();
		TASK_RESULT execute(core::Context *context);
	private:
};
#endif

