#include "TaskAsk.h"

TaskAsk::TaskAsk(std::string varName, std::string bodyTitle) : core::Task("Ask" + varName) , varName(varName), bodyTitle(bodyTitle){
}

TaskAsk::~TaskAsk() {
}

std::string TaskAsk::getVarName() const{
	return this->varName;
}
