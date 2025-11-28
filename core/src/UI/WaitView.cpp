// related header --------------------------------------------------------------------------------------
#include "WaitView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

WaitView::WaitView() {
	this->setHtmlTemplate("WaitView.html");
}

void WaitView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void WaitView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}



void WaitView::prepareContent() {
	char tmp[5];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

}

WaitView::VIEW_RESULT WaitView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	this->trxID = uiInvokeURLAsync(this->values, this->htmlTemplate);
	return OK;
}

void WaitView::cancel() {
	uiInvokeCancelAsync(this->trxID);
}
