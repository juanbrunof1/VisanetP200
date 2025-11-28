/*
 * CommandTemplate.h
 *
 *  Created on: 18/8/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_COMMANDTEMPLATE_H_
#define SRC_COMM_COMMANDTEMPLATE_H_

#include <list>
#include <vector>
#include <string>
#include "FieldType.h"

class Field;

using namespace std;

class CommandTemplate {
public:
	typedef vector<Field> FieldMap;

	CommandTemplate(string name);
	virtual ~CommandTemplate();

	string getName();
	int getLen();
	int getLRC();

//	Field getFiled(int index);
	void addField(Field field);
	void addField(int len, string name, FieldType type);

	FieldMap getFields();

	void setLen(int len);
	void setLrc(int lrc);

private:
	FieldMap _fields;
	string _name;
	int _len;
	int _lrc;
};

#endif /* SRC_COMM_COMMANDTEMPLATE_H_ */
