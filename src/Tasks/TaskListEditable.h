#ifndef SRC_TASKS_TASKLISTEDITABLE_H_
#define SRC_TASKS_TASKLISTEDITABLE_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
// other libs headers ----------------------------------------------------------------------------------
#include <vector>
// project headers -------------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings ---------------------------------------------------------------------
#include <bits/stringfwd.h>
class TransactionData;
class StandardModel;
using core::Context;

/**
 *  @brief Task for list editable values
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  12-10-2017
 */
class TaskListEditable : public core::Task{
public:
	TaskListEditable();
	virtual ~TaskListEditable();
	/**
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT execute(core::Context *context);
	/**
	 * @brief Add new task associated to submenu
	 *
	 * @param task - taskAsk pointer object
	 */
	void addAnchoredTask(TaskAsk* task);

	/**
	 * @brief Add table model
	 *
	 * @param model - Table Model pointer object
	 */
	TaskListEditable* addModel(StandardModel* model);

private:
	std::vector<TaskAsk*> anchoredTasks;


	StandardModel* model;

	/**
	 * @brief Save data in model
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT saveData(core::Context *context);

	/**
	 * @brief Release and revert all change in memory
	 *
	 * @param  context - Current workout context
	 */
	void releaseData(core::Context *context);
};

#endif /* SRC_TASKS_TASKLISTEDITABLE_H_ */
