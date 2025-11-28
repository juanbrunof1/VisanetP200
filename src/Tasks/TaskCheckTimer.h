#ifndef SRC_TASKS_TASKCHECKTIMER_H_
#define SRC_TASKS_TASKCHECKTIMER_H_

class TaskCheckTimer : public core::Task{
public:
	TaskCheckTimer();
	virtual ~TaskCheckTimer();
	TASK_RESULT execute(core::Context *context);
};





#endif /* SRC_TASKS_TASKINITTIMER_H_ */
