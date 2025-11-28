#ifndef SRC_TASKS_ASKNUMBER6_H_INCLUDED
#define SRC_TASKS_ASKNUMBER6_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
#include "../UI/InputView.h"
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings----------------------------------------------------------------------
#include <bits/stringfwd.h>

class TaskAskNumber6: public TaskAsk {
	public:
		/**
		 * @brief Class constructor
		 *
		 * @param varName   - variable name to add in textvars map
		 */
		TaskAskNumber6(std::string varName, std::string bodyTitle);

		/**
		 * @brief Class destructor
		 *
		 */
		virtual ~TaskAskNumber6();

		/**
		 * @brief Execute task
		 *
		 * @param context
		 * @return
		 */
		TASK_RESULT execute(core::Context *context);

		TaskAskNumber6* setInputValue(std::string text);

	private:
		InputView view;
		int presicion;

};

#endif

