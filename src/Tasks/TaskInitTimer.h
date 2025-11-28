/*
 * TaskInitTimer.h
 *
 *  Created on: 9 may. 2018
 *      Author: RaudiS1
 */

#ifndef SRC_TASKS_TASKINITTIMER_H_
#define SRC_TASKS_TASKINITTIMER_H_

class TaskInitTimer : public core::Task{
public:
	TaskInitTimer();
	virtual ~TaskInitTimer();
	TASK_RESULT execute(core::Context *context);
};





#endif /* SRC_TASKS_TASKINITTIMER_H_ */
