/*
 * CommandTemplate.cpp
 *
 *  Created on: 18/8/2017
 *      Author: ArielG3
 */

#include "CommandTemplate.h"
#include "Field.h"


CommandTemplate::CommandTemplate(string name) {
	this->_name = name;
	this->_len = 0;
	this->_lrc = 0;
}

CommandTemplate::~CommandTemplate() {
	// TODO Auto-generated destructor stub
}

string CommandTemplate::getName() {
	return this->_name;
}

int CommandTemplate::getLen() {
	return this->_len;
}

int CommandTemplate::getLRC() {
	return this->_lrc;
}

//Field CommandTemplate::getFiled(int index) {
//	return this->_fields.[index];
//}

void CommandTemplate::addField(int len, string name, FieldType type) {
	this->_fields.push_back(Field(len, name, type));
}

void CommandTemplate::addField(Field field) {
	this->_fields.push_back(field);
}

void CommandTemplate::setLen(int len) {
	this->_len = len;
}

CommandTemplate::FieldMap CommandTemplate::getFields() {
	return this->_fields;
}

void CommandTemplate::setLrc(int lrc) {
	this->_lrc = lrc;
}
