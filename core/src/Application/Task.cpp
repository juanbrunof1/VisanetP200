// related header --------------------------------------------------------------------------------------
#include "Task.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------


using namespace core;


//Task::Task() {};
Task::Task(std::string name) : name(name) { this->currSubtaskIdx=0;}
Task::Task(std::string name, std::string jumpToTask) : name(name), jumpToTask(jumpToTask) { this->currSubtaskIdx=0; }


Task::~Task() {
	for(int i=0; i<this->subtasks.size(); i++) {
		delete this->subtasks[i];
	}
};

std::string Task::getName() const {
	return this->name;
}

Task::TASK_RESULT Task::execute(Context *context) {
	return SUCCESS;
}

void Task::setJumpToTask(std::string taskName) {
	this->jumpToTask = taskName;
}

std::string Task::getJumpToTask() {
	return this->jumpToTask;
}

Task::TASK_RESULT Task::addSubTask(Task *subtask) {
	this->subtasks.push_back(subtask);
	return SUCCESS;
}


Task* Task::getFirstSubtask() {
	this->currSubtaskIdx=0;
	if(this->currSubtaskIdx>=this->subtasks.size()) return NULL;
	return(this->subtasks[currSubtaskIdx]);
}

Task* Task::getNextSubtask() {
	this->currSubtaskIdx++;
	if(this->currSubtaskIdx>=this->subtasks.size()) return NULL;
	return(this->subtasks[currSubtaskIdx]);
}
