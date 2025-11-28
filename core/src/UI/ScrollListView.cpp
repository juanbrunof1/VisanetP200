// related header --------------------------------------------------------------------------------------
#include "ScrollListView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <list>
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;


ScrollListView::ScrollListView() {
	int dev_height = 0;

	//TODO : ver otras m�tricas
	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_HEIGHT, &dev_height);
	if(dev_height == 480) this->maxItemsPerPage = 5;
	else if(dev_height == 240) this->maxItemsPerPage = 4;
	else if(dev_height == 64) this->maxItemsPerPage = 3;
	else this->maxItemsPerPage=5;

	this->setHtmlTemplate("ScrollListView.html");
	this->currentPage = 1;
	this->enabledButtonCancel = true;
}

void ScrollListView::addSelectOption(std::string label, int key) {
	this->selectItems.push_back(SelectOption(label, key));
}


std::string ScrollListView::getSelectOptionLabel(int key) {
	std::list<SelectOption>::iterator it = this->selectItems.begin();

	while (it != this->selectItems.end()) {
		if((*it).key==key) return (*it).label;
		++it;
	}

	return "";
}


void ScrollListView::prepareContent() {
	char tmp[5];

	if(this->headerTitle.empty() || !this->headerTitle.size()) {
		values["header_title_visibility"]="disabled";
	}
	else {
		values["header_title_visibility"]="enabled";
		values["header_title"] = this->headerTitle;
	}

	values["bttn_cancel"]="Cancelar";
	values["bttn_prev"]="Prev";
	values["bttn_next"]="Next";

	sprintf(tmp, "%d", (int)BaseView::OK);
	values["ret_code_enter"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::PREV);
	values["ret_code_prev"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::NEXT);
	values["ret_code_next"]=tmp;

	if(this->enabledButtonCancel) {
		values["bttn_cancel_enability"]="enabled";
	}
	else {
		values["bttn_cancel_enability"]="disabled";
	}

	values["timer_value"]="30";

}

BaseView::VIEW_RESULT ScrollListView::show() {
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
void ScrollListView::preparePage() {
	std::list<SelectOption>::iterator it = this->selectItems.begin();
	int numKey=1;
	int j=0;
	char temp[5+1];
	JSObject jsobj;

	std::advance(it,(this->currentPage-1)*this->maxItemsPerPage);

	while (it != this->selectItems.end()) {
		sprintf(temp, "%d", numKey++);
  		//if(numKey>9) numKey=1; jbf jun2020 JUST TESTING
  		if(numKey>10) numKey=1;
		jsobj[j]("text")=(*it).label;
		jsobj[j]("num_key")=temp;
		jsobj[j]("retcode")=(*it).key;
		j++;
		++it;
		if(j>=this->maxItemsPerPage) break;
	}
	values["select_items"] = jsobj.dump();


	if(this->prevPageAvailable()) values["bttn_prev_page_enability"]="enabled";
	else values["bttn_prev_page_enability"]="disabled";

	if(this->nextPageAvailable()) values["bttn_next_page_enability"]="enabled";
	else values["bttn_next_page_enability"]="disabled";

	processNavEnability();
}

/**
 *
 * @return
 */
bool ScrollListView::nextPageAvailable() {
	if(this->currentPage*this->maxItemsPerPage<this->selectItems.size()) return true;
	return false;
}

/**
 *
 * @return
 */
bool ScrollListView::prevPageAvailable() {
	if(this->currentPage>1) return true;
	return false;
}

void ScrollListView::enableButtonOK(bool enabled) {
	this->enabledButtonOK=enabled;
}

void ScrollListView::enableButtonCancel(bool enabled) {
	this->enabledButtonCancel=enabled;
}

void ScrollListView::processNavEnability() {
	int navenability = 0;
	navenability += 1; //Always enable "Back"
	if(this->nextPageAvailable()) navenability += NEXT_PAGE_MENU;
	if(this->prevPageAvailable()) navenability += PREV_PAGE_MENU;

	char navimg[20];

	sprintf(navimg, "Nav%d.png", navenability);
	LOGF_TRACE("Nav enability image is %s (%d)", navimg, navenability);
	values["nav_img"]= navimg;
}
