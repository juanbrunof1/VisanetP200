// related header --------------------------------------------------------------------------------------
#include "YesNoMessageView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

YesNoMessageView::YesNoMessageView() {
	this->setHtmlTemplate("AlertYesNoView.html");
}
void YesNoMessageView::setHeaderTitle(std::string header) {
	this->bodyHeader = header;
}

void YesNoMessageView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void YesNoMessageView::setBodyMessage(std::string message){
	this->bodyMessage=message;
}

void YesNoMessageView::prepareContent() {
	char tmp[5];

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::YES);
	values["ret_code_yes"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::NO);
	values["ret_code_no"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)(this->timeOut));
	values["view_timeout"]=tmp;

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;


	values["body_message"] = this->bodyMessage;

}
void YesNoMessageView::setTimeOut(int timeOut) {
	this->timeOut = timeOut;
}

YesNoMessageView::VIEW_RESULT YesNoMessageView::show() {
	this->prepareContent();
	return BaseView::show();
}
