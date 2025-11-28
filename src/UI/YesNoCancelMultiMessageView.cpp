// related header --------------------------------------------------------------------------------------
#include "YesNoCancelMultiMessageView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

YesNoCancelMultiMessageView::YesNoCancelMultiMessageView() {
	this->setHtmlTemplate("YesNoCancelMultiMessageView.html");
}

void YesNoCancelMultiMessageView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void YesNoCancelMultiMessageView::addBodyMessage(std::string caption, std::string value){
	this->bodyMessages.push_back(std::make_pair<std::string, std::string>(caption, value));
}

void YesNoCancelMultiMessageView::prepareContent() {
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


	std::list< std::pair<std::string, std::string> >::const_iterator it = this->bodyMessages.begin();
	int j=0;
	JSObject jsobjMessages;
	while (it != this->bodyMessages.end()) {
		jsobjMessages[j]("caption") = (*it).first;
		jsobjMessages[j]("value") = (*it).second;
		j++;
		it++;
	}
	values["body_message"] = jsobjMessages.dump();

}
void YesNoCancelMultiMessageView::setTimeOut(int timeOut) {
	this->timeOut = timeOut;
}

YesNoCancelMultiMessageView::VIEW_RESULT YesNoCancelMultiMessageView::show() {
	this->prepareContent();
	return BaseView::show();
}
