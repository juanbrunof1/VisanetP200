/*
 * TaskEMVTags.h
 *
 *  Created on: 10/4/2017
 *      Author: GabrielaT1
 */

#ifndef SRC_TASKS_TASKEMVTAGS_H_
#define SRC_TASKS_TASKEMVTAGS_H_

// c/c++ system headers --------------------------------------------------------------------------------
#include <Application/Task.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskEMVTags : public core::Task {
	public:
		TaskEMVTags() : core::Task("EMVTags") {};
		~TaskEMVTags();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif


