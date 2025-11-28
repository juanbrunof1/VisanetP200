#include "StandardBinModel.h"

StandardBinModel::StandardBinModel() {
}

StandardBinModel::~StandardBinModel() {
}

unsigned int StandardBinModel::getRowCount() const{
	return this->items.size();
}

void StandardBinModel::addRow(const StandardBinItem& item){
	this->items.push_back(item);
}

StandardBinItem StandardBinModel::getRow(int index) const{
	return this->items[index];
}

void StandardBinModel::updateRow(int index, const StandardBinItem& item){
	this->items[index] = item;
}

void StandardBinModel::deleteRow(int index){

	this->items.erase(items.begin()+index);

}





