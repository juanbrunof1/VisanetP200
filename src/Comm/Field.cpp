/*
 * Field.cpp
 *
 *  Created on: 18/8/2017
 *      Author: ArielG3
 */

#include "Field.h"
#include <string.h>


Field::Field(int len, string name, FieldType type) {
	this->_len = len;
	this->_name = name;
	this->_type = type;
}

//Field::Field(const Field& other){
//	this->_len = other._len;
//	this->_name = other._name;
//	this->_type = other._type;
//}
//
//Field& Field::operator =(const Field& other){
//	if (this != &other) {
//			this->_len = other._len;
//			this->_name = other._name;
//			this->_type = other._type;
//	        }
//	    return *this;
//	}

Field::~Field() {
	// TODO Auto-generated destructor stub
}

int Field::getLen() {
	return this->_len;
}

string Field::getName() {
	return this->_name;
}

FieldType Field::getType() {
	return this->_type;
}
