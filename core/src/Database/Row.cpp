// related header --------------------------------------------------------------------------------------
#include "Row.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <algorithm>
#include <map>
#include <unistd.h>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;

Row::Row() {}

Row::~Row() {}

void Row::clear() {
	this->fields.clear();
}

void Row::setField(std::string key, std::string value) {
	this->fields[key] = value;
}

unsigned int Row::getFieldCount() {
	return(this->fields.size());
}


std::string Row::getFieldValue(std::string key) {
	std::transform(key.begin(), key.end(), key.begin(), tolower);

	std::map<std::string, std::string>::iterator it;
	it = this->fields.find(key);
	if(it!=this->fields.end()) return(it->second);
	return NULL;
}
