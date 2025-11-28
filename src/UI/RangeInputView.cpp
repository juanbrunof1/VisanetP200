// related header --------------------------------------------------------------------------------------
#include <string>
#include <stdio.h>
#include <utility>
#include <algorithm>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
#include "../VSApplication.h"
#include <sysinfo/sysbeep.h>
#include <cstdlib>
// #include <sysinfo/sysinfo.h>
// #include "../UI/BrandingImageView.h"

#include "RangeInputView.h"
// project headers -------------------------------------------------------------------------------------
// using function/class/vars inside namespaces ---------------------------------------------------------
using std::string;
using std::vector;
using std::make_pair;
using core::BaseView;
using vfigui::JSObject;
using vfigui::uiInvokeURL;

RangeInputView::RangeInputView() {
	this->setHtmlTemplate("RangeInputView.html");
	this->values.clear();
	this->rangeItems.clear();
	this->timeOut = 30;
	this->currentPage = 1;
}

void RangeInputView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void RangeInputView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}


void RangeInputView::addOption(string value) {
	this->rangeItems.push_back(value);
}


std::string RangeInputView::getOption() {
	std::list<std::string>::iterator it = this->rangeItems.begin();
	std::string value;
	std::advance(it,this->currentPage - 1);
	if (it != this->rangeItems.end()) {
		value = (*it);
	}
	int volume;
	volume = atoi(value.c_str());
	// if (this->bodyTitle == "INGRESE EL VOLUMEN PARA VIDEOS") {
	// 	int ret_val = -1;
	// 	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_VOLUME, volume);
	// 	LOGF_TRACE("Set SYS_PROP_VOLUME ret_val = %d", ret_val);
	// 	// vfihtml::stringmap valuesNull;
	// 	// uiInvokeURL(valuesNull, "playWav.html");
	// 	// uiInvokeURL(valuesNull, "PlayAvi.html");
	// 	BrandingImageView view;
	// 	view.setTimeOut(-1);
	// 	view.setBodyMessage("Visa.avi");
	// 	view.setBodyTitle("VISANET");
	// 	view.setVideo("Visa.avi");
	// 	view.show();
	// } else {
	// // if (this->bodyTitle == "INGRESE EL VOLUMEN PARA SONIDOS") {
	// 	VSApplication::instance()->setBeepVolume(volume);
	// 	vfisysinfo::sysBeepError(VSApplication::instance()->getBeepVolume());
	// }

	LOGF_TRACE("VALUE %s", value.c_str());
	return value;
}

void RangeInputView::setActiveOption(std::string value){
	std::list<std::string>::iterator iter = std::find (this->rangeItems.begin(), this->rangeItems.end(), value);
	if(iter != this->rangeItems.end()){
		this->currentPage = std::distance(this->rangeItems.begin(), iter) + 1;
	}
	else{
		this->currentPage = 1;
	}
}

BaseView::VIEW_RESULT RangeInputView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	while(1) {
		this->prepareOption();
		int res = uiInvokeURL(this->values, this->htmlTemplate);

		switch(res) {
			case PREV:									// Move to previous options value
				if(this->prevPageAvailable()) {
					this->currentPage--;
				}
				break;
			case NEXT:									// Move to next options value
				if(this->nextPageAvailable()) {
					this->currentPage++;
				}
				break;
			default:
				return (VIEW_RESULT) res;
		}
	}
}

void RangeInputView::prepareContent() {
	char tmp[50];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;

	values["text_down"] = "BAJAR";
	values["text_up"] = "SUBIR";
	values["input_type"] = "range";

	sprintf(tmp, "%d", (int)BaseView::OK); values["ret_code_enter"]=tmp;
	sprintf(tmp, "%d", (int)BaseView::CANCEL); values["ret_code_cancel"]=tmp;
	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);	values["ret_code_timeout"]=tmp;
	this->timeOut > 0	? sprintf(tmp,  "%dms" , ( (int)this->timeOut * 1000))
						: sprintf(tmp,  "%d" , -1 );
	values["input_timeout"]=tmp;
}


void RangeInputView::prepareOption() {
		values["input_field"] = getOption();
}

bool RangeInputView::nextPageAvailable() {
	if(this->currentPage<this->rangeItems.size() - 1) return true;
	return false;
}

bool RangeInputView::prevPageAvailable() {
	if(this->currentPage>1) return true;
	return false;
}

void RangeInputView::setInputTimeOut(int timeOut){
	this->timeOut = timeOut;
}

