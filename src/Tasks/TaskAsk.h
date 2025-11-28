#ifndef SRC_TASKS_TASKASK_H_
#define SRC_TASKS_TASKASK_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings----------------------------------------------------------------------
#include <bits/stringfwd.h>
using core::Context;

/**
 *  @brief Task for ask any entry
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  20-03-2017
 */
class TaskAsk: public core::Task {
public:
	TaskAsk(std::string varName, std::string bodyTitle);
	virtual ~TaskAsk();
	virtual TASK_RESULT execute(Context *context) = 0;
	virtual TaskAsk* setInputValue(std::string text) = 0;
	std::string getVarName() const;
protected:
	std::string varName;
	std::string bodyTitle;

};

#endif /* SRC_TASKS_TASKASK_H_ */
