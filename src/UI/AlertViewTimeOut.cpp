// related header --------------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>

#include "AlertViewTimeOut.h"
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

AlertViewTimeOut::AlertViewTimeOut() : buttonsVisibility(true),timeOut(5) {
	this->setHtmlTemplate("AlertMessageViewTimeOut.html");
}

void AlertViewTimeOut::setHideButtons(bool buttonsVisibility){
	this->buttonsVisibility = buttonsVisibility;
}

void AlertViewTimeOut::setTimeOut(int timeOut) {
	this->timeOut = timeOut;
}


void AlertViewTimeOut::prepareContent() {
	char tmp[5];
	values["bttn_visibility"]= (this->buttonsVisibility) ? "visible" : "hidden";

	sprintf(tmp, "%d", (int)(this->timeOut * 1000));
	values["view_timeout"]=tmp;

	AlertView::prepareContent();
}
