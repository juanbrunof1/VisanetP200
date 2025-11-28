/*
 * TaskAskRange.h
 *
 *  Created on: 30 nov. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_TASKS_TASKASKRANGE_H_
#define SRC_TASKS_TASKASKRANGE_H_

// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <bits/stringfwd.h>
#include "../UI/RangeInputView.h"

/**
 *  @brief Task for ask range options
 *	@see  UI/RangeInputView class definition
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  30-11-2017
 */
class TaskAskRange: public TaskAsk {
	public:
		/**
		 * @brief Class constructor
		 *
		 * @param varName   		- variable name to add in textvars map
		 * @param bodyTitle   		- caption
		 * @param selectPrefix 		- prefix for search macro values in database
		 */
		TaskAskRange(std::string varName, std::string bodyTitle, std::string selectPrefix);

		/**
		 * @brief Class destructor
		 *
		 */
		virtual ~TaskAskRange();

		/**
		 * @brief Execute task
		 *
		 * @param context
		 * @return
		 */
		TASK_RESULT execute(core::Context *context);

		TaskAskRange* setInputValue(std::string value);

	private:
		RangeInputView view;
		std::string selectPrefix;
		std::string value;

};
#endif /* SRC_TASKS_TASKASKRANGE_H_ */
