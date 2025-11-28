#pragma once

#include <string>

class cfg_item {
public:
	cfg_item(std::string section, int index, std::string fieldName, std::string value);
	std::string Container;
	int Index;
	std::string FieldName;
	std::string Value;
	cfg_item();
	virtual ~cfg_item();
};

