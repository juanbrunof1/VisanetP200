#ifndef SRC_TASKS_TASKLISTEDITBINES_H_
#define SRC_TASKS_TASKLISTEDITBINES_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include "TaskAsk.h"
#include "../UI/ValueScrollBinView.h"
// other libs headers ----------------------------------------------------------------------------------
#include <vector>
// project headers -------------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings ---------------------------------------------------------------------
#include <bits/stringfwd.h>
class TransactionData;
class StandardBinModel;
using core::Context;

/**
 *  @brief Task for list editable values
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  12-10-2017
 */
class TaskListEditBines : public core::Task{
public:
	TaskListEditBines();
	virtual ~TaskListEditBines();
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
	TaskListEditBines* addModel(StandardBinModel* model);

private:
	std::vector<TaskAsk*> anchoredTasks;
	

	StandardBinModel* model;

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

#endif /* SRC_TASKS_TASKLISTEDITBINES_H_ */
