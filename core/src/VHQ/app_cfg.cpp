#include <list>
#include <cstddef>
#include <sstream>

#include "app_cfg.h"
#include "cfg_item.h"

using namespace std;

void app_cfg::AddData(string section, int index, string fieldName, string value) {
	DataMap[section][index][fieldName] = value;
}

string app_cfg::GetData(string section, int index, string fieldName) {
	return DataMap[section][index][fieldName];
}

list<cfg_item> app_cfg::ToList() {
	list<cfg_item> retVal;
	cfg_item AuxItem;

	/*
	for(const auto& kvp1 : DataMap) {
		for(const auto& kvp2 : kvp1.second) {
			for(const auto& kvp3 : kvp2.second) {
				AuxItem = cfg_item(kvp1.first, kvp2.first, kvp3.first, kvp3.second);
				retVal.push_back(AuxItem);
			}
		}
	}
	*/

	typedef map<string, map<int, map<string,string> > >::iterator it_type1;
	typedef map<int, map<string,string> >::iterator it_type2;
	typedef map<string,string>::iterator it_type3;
	for(it_type1 iterator1 = DataMap.begin(); iterator1 != DataMap.end(); iterator1++) {
		for(it_type2 iterator2 = iterator1->second.begin(); iterator2 != iterator1->second.end(); iterator2++) {
			for(it_type3 iterator3 = iterator2->second.begin(); iterator3 != iterator2->second.end(); iterator3++) {
				AuxItem = cfg_item(iterator1->first, iterator2->first, iterator3->first, iterator3->second);
				retVal.push_back(AuxItem);
			}
		}
	}

	return retVal;
}

list<string> app_cfg::GetSQL() {
	list<string> retVal;

	list<cfg_item> cfgItems = ToList();
	string auxStr;
	stringstream ss1;
	stringstream ss2;
	string sqlString;
	bool pastEnd = false;
	int lastIdx = -1;

	typedef list<cfg_item>::iterator i1;
	for (i1 it = cfgItems.begin(); !pastEnd; it++ ) {
		cfg_item item = *it;
		if(it == cfgItems.end() || (item.Index!=lastIdx && lastIdx!=-1)) {
			ss1 << ")";
			ss2 << "')";
			sqlString = ss1.str() + " " + ss2.str();
			retVal.push_back(sqlString);
			ss1.str(std::string());
			ss2.str(std::string());
		}

		if(it == cfgItems.end()) {
			pastEnd = true;
		} else {
			if(item.Index!=lastIdx) {
				ss1 << "INSERT INTO " << item.Container.c_str() << " (" << item.FieldName;
				ss2 << "VALUES('" << item.Value;
				lastIdx = item.Index;
			} else {
				ss1 << ", " << item.FieldName;
				ss2 << "', '" << item.Value;
			}
		}
	}

	return retVal;
}
