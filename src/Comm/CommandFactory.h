/*
 * CommandFactory.h
 *
 *  Created on: 21/8/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_COMMANDFACTORY_H_
#define SRC_COMM_COMMANDFACTORY_H_

#include <map>
#include <string>


class CommandTemplate;

class CommandFactory {
public:
	typedef std::map<int, CommandTemplate *> FactoryMap;

	CommandFactory();
	virtual ~CommandFactory();

	CommandTemplate *build(int iid);

	FactoryMap factoryMap() const;

	bool registerFactoryMethod(int iid, CommandTemplate *commandTemplate);
	bool unregisterFactoryMethod(int &iid);

private:
	FactoryMap _factoryMap;
};

#endif /* SRC_COMM_COMMANDFACTORY_H_ */
