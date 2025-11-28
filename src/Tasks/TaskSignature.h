#ifndef SRC_TASKS_SIGNATURE_H_INCLUDED
#define SRC_TASKS_SIGNATURE_H_INCLUDED

// precompiled header
#include "../pch.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskSignature : public core::Task {
	public:
		TaskSignature() : core::Task("Signature") {};
		~TaskSignature();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
