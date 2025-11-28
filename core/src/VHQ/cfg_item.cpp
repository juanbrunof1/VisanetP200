#include "cfg_item.h"

cfg_item::cfg_item() {
	// TODO Auto-generated constructor stub

}

cfg_item::cfg_item(std::string container, int index, std::string fieldName, std::string value) {
	Container = container;
	this->Index = index;
	FieldName = fieldName;
	Value = value;
}

cfg_item::~cfg_item() {
	// TODO Auto-generated destructor stub
}
