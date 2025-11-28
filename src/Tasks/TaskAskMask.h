#ifndef SRC_TASKS_TASKASKMASK_H_
#define SRC_TASKS_TASKASKMASK_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
#include "../UI/InputView.h"
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings----------------------------------------------------------------------
#include <bits/stringfwd.h>

#define PASSWORD_SIZE 5
/**
 *  @brief Task for ask any entry type mask
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  16-03-2017
 */
class TaskAskMask: public TaskAsk {
	public:
	typedef enum  {	TEXT,
					NUMERIC,
					PASSWORD,
					PIN,
					MASKED}  ASK_INPUT_TYPE;

		/**
		 * @brief Class constructor
		 *
		 * @param varName   - variable name to add in textvars map
		 * @param bodyTitle - caption
		 */
		TaskAskMask(std::string varName, std::string bodyTitle, ASK_INPUT_TYPE inputType);

		/**
		 * @brief Class destructor
		 *
		 */
		virtual ~TaskAskMask();

		/**
		 * @brief Execute task
		 *
		 * @param context
		 * @return
		 */
		TASK_RESULT execute(core::Context *context);

		TaskAskMask* setInputMask(std::string mask);

		TaskAskMask* setNumberPrecision(unsigned char presicion);

		TaskAskMask* setInputMinLen(unsigned char len);

		TaskAskMask* setInputMaxLen(unsigned char len);

		TaskAskMask* setAllowedChars(std::string allowed);

		TaskAskMask* setInputValue(std::string text);

		bool IsValidValue(std::string inputValue);

	private:
		InputView view;
		ASK_INPUT_TYPE inputType;

};

#endif /* SRC_TASKS_TASKASKMASKH_ */
