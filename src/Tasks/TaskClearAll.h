#ifndef SRC_TASKS_TaskClearAll_H_
#define SRC_TASKS_TaskClearAll_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
#include <vector>
// project headers -------------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings ---------------------------------------------------------------------
#include <bits/stringfwd.h>
class TransactionData;
using core::Context;

/**
 *  @brief Class task for clear old data in transaction data
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  23-08-2017
 */
class TaskClearAll : public core::Task{
public:
	TaskClearAll();
	virtual ~TaskClearAll();
	/**
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT execute(core::Context *context);
};

#endif /* SRC_TASKS_TASKADDITEMPURCHASE_H_ */
