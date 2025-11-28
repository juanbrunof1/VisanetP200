// related header --------------------------------------------------------------------------------------
#include "YesNoCancelView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

YesNoCancelView::YesNoCancelView() {
	this->setHtmlTemplate("YesNoCancelView.html");
}

void YesNoCancelView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void YesNoCancelView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}



void YesNoCancelView::prepareContent() {
	char tmp[5];

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::YES);
	values["ret_code_yes"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::NO);
	values["ret_code_no"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;

}


YesNoCancelView::VIEW_RESULT YesNoCancelView::show() {
	this->prepareContent();
	return BaseView::show();
}
