// related header --------------------------------------------------------------------------------------
#include "RemoveCardView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

RemoveCardView::RemoveCardView() {
	this->setHtmlTemplate("RemoveCardView.html");
}

void RemoveCardView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void RemoveCardView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}



void RemoveCardView::prepareContent() {
	char tmp[5];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

}

RemoveCardView::VIEW_RESULT RemoveCardView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	int res = uiInvokeURLAsync(this->values, this->htmlTemplate);
	return OK;
}


