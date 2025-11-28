/*
 * TreeItem.cpp
 *
 *  Created on: 29 nov. 2017
 *      Author: RaudiS1
 */

#include "TreeItem.h"

TreeItem::TreeItem(const  std::vector<TreeItem*> childItems, TreeItem *parentItem) {
	this->m_childItems = childItems;
	this->m_parentItem = parentItem;
}

TreeItem::~TreeItem() {
	delete m_parentItem;
	m_parentItem = NULL;
}


void TreeItem::appendChild(TreeItem *child){
	this->m_childItems.push_back(child);
}
TreeItem *TreeItem::child(int row){
	return row >= 0 && row < childCount() ? this->m_childItems[row] : NULL;
}
int TreeItem::childCount() const{
	return this->m_childItems.size();
}
TreeItem *TreeItem::parentItem(){
	return this->m_parentItem;
}
