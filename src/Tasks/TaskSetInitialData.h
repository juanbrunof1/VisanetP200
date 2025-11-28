#ifndef SRC_TASKS_SETINITIALDATA_H_INCLUDED
#define SRC_TASKS_SETINITIALDATA_H_INCLUDED

// precompiled header
#include "../pch.h"

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskSetInitialData : public core::Task {
	public:
		TaskSetInitialData() : core::Task("SetInitialData") {};
		~TaskSetInitialData();
		TASK_RESULT execute(core::Context *context);
	private:
		core::Context *context;
		std::string getConfigValue(std::string columnName);

		// jbf 20200621
		std::string getConfigXtraValue(std::string columnName);
};
#endif
