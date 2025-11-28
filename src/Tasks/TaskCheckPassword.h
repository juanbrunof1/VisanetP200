#ifndef SRC_TASKS_CHECKPASSWORD_H_INCLUDED
#define SRC_TASKS_CHECKPASSWORD_H_INCLUDED

// precompiled header
#include <Application/Task.h>
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskCheckPassword : public core::Task {
	public:
		TaskCheckPassword() : core::Task("CheckPassword") {};
		~TaskCheckPassword();
		TASK_RESULT execute(core::Context *context);
	private:
		std::string passwordPrompt;
		std::string password;
		TASK_RESULT verifyPassword(std::string viewTitle);
};
#endif
