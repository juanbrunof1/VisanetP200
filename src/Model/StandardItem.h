/*
 * ItemModel.h
 *
 *  Created on: 13 oct. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_MODEL_STANDARDITEM_H_
#define SRC_MODEL_STANDARDITEM_H_
#include <string>
#include <cstring>

class StandardItem {
	public:

	typedef enum  {	TEXT = 0,
					NUMERIC,
					PASSWORD,
					PIN,
					MASKED,
					SELECT,
					RANGE}  VALUE_TYPE;
	 /*
	 * @param name
	 * @param value
	 * @param type
	 */
		StandardItem(std::string name = "", std::string value = "", VALUE_TYPE type = TEXT) :
				name(name), value(value), type(type) {
		}

		std::string name;
		std::string value;
		VALUE_TYPE type;
};

#endif /* SRC_MODEL_STANDARDITEM_H_ */
