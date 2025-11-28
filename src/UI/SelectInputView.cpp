// related header --------------------------------------------------------------------------------------
#include <string>
#include <stdio.h>
#include <utility>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>

#include "SelectInputView.h"
// project headers -------------------------------------------------------------------------------------
// using function/class/vars inside namespaces ---------------------------------------------------------
using std::string;
using std::vector;
using std::make_pair;
using core::BaseView;
using vfigui::JSObject;
using vfigui::uiInvokeURL;

SelectInputView::SelectInputView() {
	this->setHtmlTemplate("SelectInputView.html");
	this->selectType = FALSE;
	this->values.clear();
	this->selectItems.clear();
	this->timeOut = 30;
}

void SelectInputView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void SelectInputView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

void SelectInputView::setSelectType(SelectTypes selectType) {
	this->selectType = selectType;
}

SelectInputView::SelectTypes SelectInputView::getSelectType() {
	return this->selectType;
}

void SelectInputView::addSelectOption(int key, string value) {
	this->selectItems.insert(make_pair<int,string>(key,value));
}


string SelectInputView::getSelectOption(int key) {
	std::map<int, string>::iterator iter = this->selectItems.find(key);
	return ( iter != this->selectItems.end()) ? iter->second : ""/*UNKNOWN VALUE*/;
}

BaseView::VIEW_RESULT SelectInputView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	int res = uiInvokeURL(this->values, this->htmlTemplate);
	this->selectType = (res == 1 || res == 2) ? static_cast<SelectInputView::SelectTypes>(res) : this->selectType;
	return (VIEW_RESULT) res;
}

void SelectInputView::prepareContent() {
	char tmp[50];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;

	values["text_select_true"] = selectItems[1];
	values["text_select_false"] = selectItems[2];
	values["input_type"] = "select";

	switch(this->selectType) {
		case FALSE:
			values["enable_select_true"] = "";
			values["enable_select_false"] = "disabled";
			break;
		case TRUE:
			values["enable_select_true"] = "disabled";
			values["enable_select_false"] = "";
			break;
	}

	sprintf(tmp, "%d", (int)BaseView::OK); values["ret_code_enter"]=tmp;
	sprintf(tmp, "%d", (int)BaseView::CANCEL); values["ret_code_cancel"]=tmp;
	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);	values["ret_code_timeout"]=tmp;
	this->timeOut > 0	? sprintf(tmp,  "%dms" , ( (int)this->timeOut * 1000))
						: sprintf(tmp,  "%d" , -1 );
	values["input_timeout"]=tmp;

}

void SelectInputView::setInputTimeOut(int timeOut){
	this->timeOut = timeOut;
}
