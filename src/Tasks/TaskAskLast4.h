#ifndef SRC_TASKS_ASKLAST4_H_INCLUDED
#define SRC_TASKS_ASKLAST4_H_INCLUDED

// precompiled header
#include <Application/Task.h>
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskAskLast4 : public core::Task {
	public:
		typedef enum { 	ASK_NEVER = 0,
						ASK_MANUAL = 1,
						ASK_ALWAYS = 2
		             } CVV_POLICY;
		TaskAskLast4() : core::Task("AskLast4") {};
		~TaskAskLast4();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif

