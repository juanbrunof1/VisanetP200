#ifndef SRC_TASKS_TASKASKINTEGER_H_
#define SRC_TASKS_TASKASKINTEGER_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
#include "../UI/InputView.h"
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings----------------------------------------------------------------------
#include <bits/stringfwd.h>

/**
 *  @brief Task for ask any entry type integer
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  16-03-2017
 */
class TaskAskInteger: public TaskAsk {
	public:
		/**
		 * @brief Class constructor
		 *
		 * @param varName   - variable name to add in textvars map
		 */
		TaskAskInteger(std::string varName, std::string bodyTitle);

		/**
		 * @brief Class destructor
		 *
		 */
		virtual ~TaskAskInteger();

		/**
		 * @brief Execute task
		 *
		 * @param context
		 * @return
		 */
		TASK_RESULT execute(core::Context *context);

		TaskAskInteger* setInputValue(std::string text);

	private:
		InputView view;
		int presicion;

};

#endif /* SRC_TASKS_TASKASKINTEGER_H_ */
