#ifndef SRC_TASKS_TASKCONFIRMAMOUNT_H_
#define SRC_TASKS_TASKCONFIRMAMOUNT_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// project headers -------------------------------------------------------------------------------------

using core::Context;

/**
 */
class TaskConfirmAmount : public core::Task{
public:
	TaskConfirmAmount();
	virtual ~TaskConfirmAmount();
	/**
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT execute(core::Context *context);
};

#endif /* SRC_TASKS_TASKCONFIRMAMOUNT_H_ */
