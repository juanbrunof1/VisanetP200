// related header --------------------------------------------------------------------------------------
#include "AlertView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

AlertView::AlertView() {
	this->setHtmlTemplate("AlertMessageView.html");
	this->timeOut = 5; //JRS  04/04/2017 DEFAULT 30 Segundos
}

void AlertView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void AlertView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

//JRS  04/04/2017
void AlertView::setInputTimeOut(unsigned char timeOut) {
	this->timeOut = timeOut;
}


void AlertView::prepareContent() {
	char tmp[30];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["bttn_enter"]="Enter";
	values["cancel_enability"]="disabled";

	memset(tmp,0,sizeof(tmp));
	sprintf(tmp, "%d", (int)BaseView::OK);
	values["ret_code_enter"]=tmp;

	memset(tmp,0,sizeof(tmp));
	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	memset(tmp,0,sizeof(tmp));
	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	//JRS  04/04/2017 
	memset(tmp,0,sizeof(tmp));
	sprintf(tmp, "%d", ( (int)this->timeOut * 1000));
	values["input_timeout"]=tmp;	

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
			values["icon"]="question";
			values["cancel_enability"]="enabled";
			break;
	}


}


AlertView::VIEW_RESULT AlertView::show(ALERT_VIEW_TYPE alertViewType) {
	this->alertViewType = alertViewType;
	return BaseView::show();
}
