#ifndef SRC_TASKS_TASKCLEARITEMPURCHASE_H_
#define SRC_TASKS_TASKCLEARITEMPURCHASE_H_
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
 *  @brief Class task for clear all current items purchase list
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  04-07-2017
 */
class TaskClearItemPurchase : public core::Task{
public:
	TaskClearItemPurchase();
	virtual ~TaskClearItemPurchase();
	/**
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT execute(core::Context *context);
};

#endif /* SRC_TASKS_TASKADDITEMPURCHASE_H_ */
