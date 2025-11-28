// related header --------------------------------------------------------------------------------------
#include "ScrollListViewChip.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <list>
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;


ScrollListViewChip::ScrollListViewChip() {
	int dev_height = 0;

	//TODO : ver otras métricas
	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_HEIGHT, &dev_height);
	if(dev_height == 240) this->maxItemsPerPage = 4;
	else if(dev_height == 64) this->maxItemsPerPage = 3;
	else if(dev_height == 320) this->maxItemsPerPage = 6;
	else this->maxItemsPerPage=5;

	this->setHtmlTemplate("IconScrollListView.html");
	this->currentPage = 1;
	this->enabledButtonCancel = true;
}

void ScrollListViewChip::addSelectOption(std::string label, int key) {
	this->selectItems.push_back(SelectOption(label, key));
}


std::string ScrollListViewChip::getSelectOptionLabel(int key) {
	std::list<SelectOption>::iterator it = this->selectItems.begin();

	while (it != this->selectItems.end()) {
		if((*it).key==key) return (*it).label;
		++it;
	}

	return "";
}

void ScrollListViewChip::setTimeOut(int timeOut){
	this->timeOut = timeOut;
}


void ScrollListViewChip::prepareContent() {
	char tmp[5];

	if(this->headerTitle.empty() || !this->headerTitle.size()) {
		values["header_title_visibility"]="disabled";
	}
	else {
		values["header_title_visibility"]="enabled";
		values["header_title"] = this->headerTitle;
	}

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::PREV);
	values["bttn_up_retcode"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::NEXT);
	values["bttn_down_retcode"]=tmp;

	sprintf(tmp, "%d", ( (int)this->timeOut));
	values["input_timeout"]=tmp;

}

BaseView::VIEW_RESULT ScrollListViewChip::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();


	while(1) {

		this->preparePage();
		int res = uiInvokeURL(this->values, this->htmlTemplate);

		LOGF_TRACE("res = %d", res);

		switch(res) {
			case PREV:									// Move to previous page
				if(this->prevPageAvailable()) {
					this->currentPage--;
				}
				break;
			case NEXT:									// Move to next page
				if(this->nextPageAvailable()) {
					this->currentPage++;
				}
				break;
			default:
				return (VIEW_RESULT) res;
		}
	}
}

/**
 *
 */
void ScrollListViewChip::preparePage() {
	std::list<SelectOption>::iterator it = this->selectItems.begin();
	int numKey=1;
	int j=0;
	char temp[5+1];
	JSObject jsobj;

	std::advance(it,(this->currentPage-1)*this->maxItemsPerPage);

	while (it != this->selectItems.end()) {
		sprintf(temp, "%d", numKey++);
		if(numKey>9) numKey=1;
		jsobj[j]("text")=(*it).label;
		jsobj[j]("num_key")=temp;
		jsobj[j]("retcode")=(*it).key;
		jsobj[j]("icon")="visa";
		j++;
		++it;
		if(j>=this->maxItemsPerPage) break;
	}
	values["select_items"] = jsobj.dump();


	if(this->prevPageAvailable()) values["bttn_prev_page_enability"]="enabled";
	else values["bttn_prev_page_enability"]="disabled";

	if(this->nextPageAvailable()) values["bttn_next_page_enability"]="enabled";
	else values["bttn_next_page_enability"]="disabled";


}

/**
 *
 * @return
 */
bool ScrollListViewChip::nextPageAvailable() {
	if(this->currentPage*this->maxItemsPerPage<this->selectItems.size()) return true;
	return false;
}

/**
 *
 * @return
 */
bool ScrollListViewChip::prevPageAvailable() {
	if(this->currentPage>1) return true;
	return false;
}

void ScrollListViewChip::enableButtonOK(bool enabled) {
	this->enabledButtonOK=enabled;
}

void ScrollListViewChip::enableButtonCancel(bool enabled) {
	this->enabledButtonCancel=enabled;
}
