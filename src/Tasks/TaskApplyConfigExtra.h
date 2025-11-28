#ifndef SRC_TASKS_TASKAPPLYCONFIGEXTRA_H_
#define SRC_TASKS_TASKAPPLYCONFIGEXTRA_H_

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
using core::Context;

/**
 *  @brief Task apply config extra for CVMs Data
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  09-11-2017
 */
class TaskApplyConfigExtra : public core::Task{
public:
	TaskApplyConfigExtra();
	virtual ~TaskApplyConfigExtra();
	/**
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT execute(core::Context *context);
};

#endif /* SRC_TASKS_TASKAPPLYCONFIGEXTRA_H_ */
