/*
 * CommandFactory.cpp
 *
 *  Created on: 21/8/2017
 *      Author: ArielG3
 */

#include "CommandFactory.h"
#include "CommandTemplate.h"

#include <syslog.h>
#include <log/liblog.h>
#include <log/logapi_stream.hpp>
#include <log/syslogcmd.h>


CommandFactory::CommandFactory()
{
	LOGF_TRACE("CONSTRUCTOR");
}

CommandFactory::~CommandFactory()
{
    for(std::map<int, CommandTemplate *>::iterator itr = this->_factoryMap.begin(); itr != this->_factoryMap.end(); itr++) {
    	LOGF_TRACE("CommandTemplate = %p", (itr->second));
        delete (itr->second);
    }
    this->_factoryMap.clear();
}

CommandTemplate *CommandFactory::build(int iid)
{
	CommandTemplate *object = 0;

	FactoryMap::iterator it = _factoryMap.find(iid);
	if (it != _factoryMap.end())
		object = _factoryMap [iid];

	return object;
}


CommandFactory::FactoryMap CommandFactory::factoryMap() const {
	return _factoryMap;
}

bool CommandFactory::registerFactoryMethod(int iid, CommandTemplate *commandTemplate) {
	bool success = false;
	if (!_factoryMap.count( iid )) {
		_factoryMap[iid]= commandTemplate;
		success = true;
	}
	return success;
}

bool CommandFactory::unregisterFactoryMethod(int &iid) {
	bool success = false;
	if (_factoryMap.count(iid)) {
		_factoryMap.erase(iid);
		success = true;
	}
	return success;
}
