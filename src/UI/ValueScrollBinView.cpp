// related header --------------------------------------------------------------------------------------
#include "ValueScrollBinView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
#include <cstdio>
#include <stdexcept>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
// using function/class/vars inside namespaces ---------------------------------------------------------
using std::string;
using std::vector;
using std::out_of_range;
using core::BaseView;
using vfigui::JSObject;
using vfigui::uiInvokeURL;


ValueScrollBinView::ValueScrollBinView() : BaseView() {
	int dev_height = 0;
	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_HEIGHT, &dev_height);
	switch (dev_height) {
		case 64:
			this->maxItemsPerPage = 3;
			break;
		case 320:
			this->maxItemsPerPage = 5;
			break;
		case 480:
			this->maxItemsPerPage = 5;
			break;
		default:
			this->maxItemsPerPage = 5;
			break;
	}

	this->setHtmlTemplate("ValueScrollBinView.html");
	this->currentPage = 1;
	this->enabledButtonCancel = true;
}

void ValueScrollBinView::addSelectOption(string label, int key, string title) {
	this->selectItems.push_back(ValueSelectOption(label, key, title));
}

void ValueScrollBinView::deleteOpcion(int key) {
	this->selectItems.erase(selectItems.begin()+key);

	
}
void ValueScrollBinView::deleteVector() {
	this->selectItems.clear();

	
}



string ValueScrollBinView::getSelectOptionLabel(int key) {
	string label;

	try {
		label = this->selectItems[key].label;
	} catch (const out_of_range& oor) {
		label = "";
	}

	return label;
}


std::string ValueScrollBinView::getSelectOptionValue(int key) {
	return  (key >= 1 && key <= this->selectItems.size()) ? this->selectItems[key - 1 ].value : "";
}

void ValueScrollBinView::prepareContent() {
	char tmp[5];

	if(this->headerTitle.empty() || !this->headerTitle.size()) {
		values["header_title_visibility"]="disabled";
	}
	else {
		values["header_title_visibility"]="enabled";
		values["header_title"] = this->headerTitle;
	}

	values["body_title"] = this->bodyTitle;

	values["bttn_prev"]="Prev";
	values["bttn_next"]="Next";
	values["bttn_enter"]="Enter";
	values["bttn_cancel"]="Cancel";


	sprintf(tmp, "%d", (int)BaseView::OK);
	values["ret_code_enter"]=tmp;
	
	sprintf(tmp, "%d", (int)BaseView::SAVEBIN);
	values["ret_save"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::PREV);
	values["bttn_up_retcode"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::NEXT);
	values["bttn_down_retcode"]=tmp;

	if(this->enabledButtonCancel) {
		values["bttn_cancel_enability"]="enabled";
	}
	else {
		values["bttn_cancel_enability"]="disabled";
	}

	values["timer_value"]="30";

}

BaseView::VIEW_RESULT ValueScrollBinView::show() {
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

void ValueScrollBinView::preparePage() {
	std::vector<ValueSelectOption>::iterator it = this->selectItems.begin();
	int numKey=1;
	int j=0;
	char temp[5+1];
	JSObject jsobj;
	std::size_t found;
	std::size_t found2;

	std::advance(it,(this->currentPage-1)*this->maxItemsPerPage);

	while (it != this->selectItems.end()) {
		sprintf(temp, "%d", numKey++);
		if(numKey>9) numKey=1;
		jsobj[j]("text")=(*it).label;
		jsobj[j]("num_key")=temp;
		jsobj[j]("retcode")=(*it).key;
		jsobj[j]("value")=(*it).value;
		
	 found=(*it).value.find('|');

	if (found!=std::string::npos) {
		jsobj[j]("value") = (*it).value.substr(0,found);
		

  
		found2=(*it).value.substr(found+1).find('|');
		if (found2!=std::string::npos) {
			jsobj[j]("value2") = (*it).value.substr(found+1,found2);
											
		LOGF_TRACE("found = %d     found2 = %d          length = %d", found,found2,(*it).value.length()-1);

			if (found+found2+2 < (*it).value.length()-1) {
				jsobj[j]("value3") = (*it).value.substr(found+found2+2);
			}
		}
	}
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

bool ValueScrollBinView::nextPageAvailable() {
	return (this->currentPage*this->maxItemsPerPage<this->selectItems.size());
}

bool ValueScrollBinView::prevPageAvailable() {
	return (this->currentPage>1);
}

void ValueScrollBinView::enableButtonOK(bool enabled) {
	this->enabledButtonOK=enabled;
}

void ValueScrollBinView::enableButtonCancel(bool enabled) {
	this->enabledButtonCancel=enabled;
}

void ValueScrollBinView::setBodyTitle(std::string title){
	this->bodyTitle = title;
}

bool ValueScrollBinView::update(int key, std::string value) {
	bool isUpdate = false;

	if (key >= 1 && key <= this->selectItems.size()) {
		this->selectItems[key - 1].value = value;
		isUpdate = true;
	}

	return isUpdate;
}
