#ifndef SRC_TASKS_TASKASKSELECT_H_
#define SRC_TASKS_TASKASKSELECT_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <bits/stringfwd.h>
#include "../UI/SelectInputView.h"

/**
 *  @brief Task for ask two options switches
 *	@see  UI/SelectInputView class definition
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  22-03-2017
 */
class TaskAskSelect: public TaskAsk {
	public:
		/**
		 * @brief Class constructor
		 *
		 * @param varName   		- variable name to add in textvars map
		 * @param bodyTitle   		- caption
		 * @param selectPrefix 		- prefix for search macro values in database
		 */
		TaskAskSelect(std::string varName, std::string bodyTitle, std::string selectPrefix);

		/**
		 * @brief Class destructor
		 *
		 */
		virtual ~TaskAskSelect();

		/**
		 * @brief Execute task
		 *
		 * @param context
		 * @return
		 */
		TASK_RESULT execute(core::Context *context);

		TaskAskSelect* setInputValue(std::string value);

	private:
		SelectInputView view;
		std::string selectPrefix;
		std::string value;

};

#endif /* SRC_TASKS_TASKASKSELECT_H_ */
