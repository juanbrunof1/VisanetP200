#include "StandardModel.h"

StandardModel::StandardModel() {
}

StandardModel::~StandardModel() {
}

unsigned int StandardModel::getRowCount() const{
	return this->items.size();
}

void StandardModel::addRow(const StandardItem& item){
	this->items.push_back(item);
}

StandardItem StandardModel::getRow(int index) const{
	return this->items[index];
}

void StandardModel::updateRow(int index, const StandardItem& item){
	this->items[index] = item;
}

