/*
 * TaskDisplayMessage.h
 *
 *  Created on:
 *      Author:
 */

#ifndef SRC_TASKS_TASKDISPLAYMESSAGE_H_
#define SRC_TASKS_TASKDISPLAYMESSAGE_H_

class TaskDisplayMessage : public core::Task {
public:
	TaskDisplayMessage(): core::Task("DisplayMessage") {};
	virtual ~TaskDisplayMessage();

	TASK_RESULT execute(core::Context *context);
	bool validateMessage(std::string message, std::string bit, int tout);
private:
	std::string getVideoName(core::Context *context, std::string binCurrent);
};

#endif /* SRC_TASKS_TASKDISPLAYMESSAGE_H_ */
