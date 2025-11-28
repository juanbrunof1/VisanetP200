// related header --------------------------------------------------------------------------------------
#include "workflow.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------


using namespace core;

Workflow::Workflow() {
	this->context = NULL;
	this->currTaskIdx = 0;
	this->showCompletionMsg = false;
};


Workflow::~Workflow() {
	for(int i=0; i<this->tasks.size(); i++) {
		delete this->tasks[i];
	}
	for(int i=0; i<this->onAbortTasks.size(); i++) {
		delete this->onAbortTasks[i];
	}
}


void Workflow::setID(int id) {
	this->id = id;
}

int Workflow::getID() {
	return this->id;
}

void Workflow::setName(std::string name) {
	this->name = name;
}

void Workflow::setShowCompletionMsg(bool show) {
	this->showCompletionMsg = show;
}

bool Workflow::getShowCompletionMsg() {
	return this->showCompletionMsg;
}

std::string Workflow::getName() const {
	return this->name;
}


Task* Workflow::addTask(Task *t) {
	this->tasks.push_back(t);
	return t;
}


Task* Workflow::addOnAbortTask(Task *t) {
	this->onAbortTasks.push_back(t);
	return t;
}

Task* Workflow::getFirstTask() {
	this->currTaskIdx=0;
	if(this->currTaskIdx>=this->tasks.size()) return NULL;
	return(this->tasks[currTaskIdx]);
}

Task* Workflow::getNextTask() {
	this->currTaskIdx++;
	if(this->currTaskIdx>=this->tasks.size()) return NULL;
	return(this->tasks[currTaskIdx]);
}


Task* Workflow::getFirstOnAbortTask() {
	this->currTaskIdx=0;
	if(this->currTaskIdx>=this->onAbortTasks.size()) return NULL;
	return(this->onAbortTasks[currTaskIdx]);
}

Task* Workflow::getNextOnAbortTask() {
	this->currTaskIdx++;
	if(this->currTaskIdx>=this->onAbortTasks.size()) return NULL;
	return(this->onAbortTasks[currTaskIdx]);
}

Task* Workflow::getTaskByName(std::string taskName) {
	Task* t;
	for(int i=0; i<this->tasks.size(); i++) {
		t = this->tasks[i];
		if(t->getName().compare(taskName)==0) {
			this->currTaskIdx = i;
			return t;
		}
	}
	return NULL;
}

