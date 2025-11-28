#ifndef SRC_TASKS_ASKSTR_H_INCLUDED
#define SRC_TASKS_ASKSTR_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
#include "../UI/InputView.h"
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings----------------------------------------------------------------------
#include <bits/stringfwd.h>

class TaskAskStr: public TaskAsk {
	public:
		/**
		 * @brief Class constructor
		 *
		 * @param varName   - variable name to add in textvars map
		 */
		TaskAskStr(std::string varName, std::string bodyTitle);

		/**
		 * @brief Class destructor
		 *
		 */
		virtual ~TaskAskStr();

		/**
		 * @brief Execute task
		 *
		 * @param context
		 * @return
		 */
		TASK_RESULT execute(core::Context *context);

		TaskAskStr* setInputValue(std::string text);

	private:
		InputView view;
		int presicion;

};

#endif

