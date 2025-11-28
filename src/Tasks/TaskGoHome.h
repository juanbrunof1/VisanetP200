#ifndef SRC_TASKS_GOHOME_H_INCLUDED
#define SRC_TASKS_GOHOME_H_INCLUDED


// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>

#include "../UI/IdleVideoView.h"
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------


class TaskGoHome : public core::Task {
	public:
		TaskGoHome() : core::Task("GoHome") {};
		~TaskGoHome();
		TASK_RESULT execute(core::Context *context);
	private:
		int uiResult;
		IdleVideoView view;

};
#endif
