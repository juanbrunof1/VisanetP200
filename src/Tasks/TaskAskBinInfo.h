#ifndef SRC_TASKS_ASKBININFO_H_INCLUDED
#define SRC_TASKS_ASKBININFO_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
#include "../UI/InputViewBinInfo.h"
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings----------------------------------------------------------------------
#include <bits/stringfwd.h>

class TaskAskBinInfo: public TaskAsk {
	public:
		/**
		 * @brief Class constructor
		 *
		 * @param varName   - variable name to add in textvars map
		 */
		TaskAskBinInfo(std::string varName, std::string bodyTitle);
		
		/**
		 * @brief Class destructor
		 *
		 */
		virtual ~TaskAskBinInfo();

		/**
		 * @brief Execute task
		 *
		 * @param context
		 * @return
		 */
		TASK_RESULT execute(core::Context *context);

		TaskAskBinInfo* setInputValue(std::string text);

	private:
		InputViewBinInfo view;
		
		int presicion;

};

#endif
