#ifndef SRC_TASKS_CONF_H_INCLUDED
#define SRC_TASKS_CONF_H_INCLUDED


// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskConfiguration : public core::Task {
	public:
    TaskConfiguration() : core::Task("Configuration") {};
		~TaskConfiguration();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
