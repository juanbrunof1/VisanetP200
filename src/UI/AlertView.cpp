#include "AlertView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

AlertView::AlertView() {
	this->setHtmlTemplate("AlertMessageView.html");
}

void AlertView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void AlertView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}



void AlertView::prepareContent() {
	char tmp[5];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["bttn_enter"]="Enter";
	values["cancel_enability"]="disabled";

	sprintf(tmp, "%d", (int)BaseView::OK);
	values["ret_code_enter"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	switch(this->alertViewType) {
		case TYPE_OK:
			values["icon"]="ok";
			break;
		case TYPE_ERROR:
			values["icon"]="error";
			break;
		case TYPE_WARNING:
			values["icon"]="warning";
			break;
		case TYPE_INFO:
			values["icon"]="info";
			break;
		case TYPE_YES_NO:
			values["cancel_enability"]="enabled";
			break;
		case TYPE_NONE:
			values["icon"]="none";
			break;
	}
}


AlertView::VIEW_RESULT AlertView::show(ALERT_VIEW_TYPE alertViewType) {
	this->alertViewType = alertViewType;
	return BaseView::show();
}
