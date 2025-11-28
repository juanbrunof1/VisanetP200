#ifndef SRC_TASKS_ASKCVV2_H_INCLUDED
#define SRC_TASKS_ASKCVV2_H_INCLUDED

// precompiled header
#include <Application/Task.h>
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskAskCVV2 : public core::Task {
	public:
		typedef enum { 	ASK_NEVER = 0,
						ASK_MANUAL = 1,
						ASK_ALWAYS = 2
		             } CVV_POLICY;

		TaskAskCVV2() : core::Task("AskCVV2") {};
		~TaskAskCVV2();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
