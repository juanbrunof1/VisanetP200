#ifndef SRC_TASKS_TASKCHECKCARDINSERTED_H_
#define SRC_TASKS_TASKCHECKCARDINSERTED_H_
// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
#include <vector>
// project headers -------------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// forward declarations and usings ---------------------------------------------------------------------
using core::Context;

/**
 *  @brief Class task for check card is inserted
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  18-09-2017
 */
class TaskCheckCardInserted : public core::Task{
public:
	TaskCheckCardInserted();
	virtual ~TaskCheckCardInserted();
	/**
	 *
	 * @param context - Current workout context
	 * @return result
	 */
	TASK_RESULT execute(core::Context *context);
};

#endif /* SRC_TASKS_TASKCHECKCARDINSERTED_H_ */
