#pragma once

#include <iostream>
#include <map>
#include <list>

#include "cfg_item.h"

class app_cfg {
	std::map<std::string, std::map<int, std::map<std::string,std::string> > > DataMap;
	std::list<cfg_item> Iterator;
	int IteratorIdx;
public:
	void AddData( std::string section, int index, std::string fieldName, std::string value);
	std::string GetData(std::string section, int index, std::string fieldName);
	std::list<cfg_item> ToList();
	std::list<std::string> GetSQL();
};
