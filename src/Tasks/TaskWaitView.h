/*
 * TaskWaitView.h
 *
 *  Created on: 28/8/2017
 *      Author: ArielG3
 */

#ifndef SRC_TASKS_TASKWAITVIEW_H_
#define SRC_TASKS_TASKWAITVIEW_H_

class TaskWaitView : public core::Task {
public:
	TaskWaitView(): core::Task("WaitView") {};
	virtual ~TaskWaitView();

	TASK_RESULT execute(core::Context *context);
};

#endif /* SRC_TASKS_TASKWAITVIEW_H_ */
