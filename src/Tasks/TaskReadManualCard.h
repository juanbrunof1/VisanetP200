#ifndef SRC_TASKS_READMANUALCARD_H_INCLUDED
#define SRC_TASKS_READMANUALCARD_H_INCLUDED

// precompiled header
#include "../pch.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskReadManualCard : public core::Task {
	public:
		TaskReadManualCard() : core::Task("ReadManualCard") {};
		~TaskReadManualCard();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
