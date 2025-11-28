/*
 * Flied.h
 *
 *  Created on: 18/8/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_FIELD_H_
#define SRC_COMM_FIELD_H_

#include "FieldType.h"
#include <string>
using namespace std;


class Field {
public:
	Field(int len=0, string name="", FieldType type=HEX);
//	Field(const Field& other);
//	Field& operator =(const Field& other);
	virtual ~Field();

	int getLen();
	string getName();
	FieldType getType();

private:
	int _len;
	string _name;
	FieldType _type;
};

#endif /* SRC_COMM_FIELD_H_ */
