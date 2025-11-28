// related header --------------------------------------------------------------------------------------
#include "PresentCardView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

PresentCardView::PresentCardView() {
	this->setHtmlTemplate("PresentCardView.html");
	this->supportsMSR = true;
	this->supportsEMVCt = false;
	this->uiId = 0;
}

void PresentCardView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void PresentCardView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

void PresentCardView::supportMSR(bool support) {
	this->supportsMSR = support;
}

void PresentCardView::supportEMVCt(bool support) {
	this->supportsEMVCt = support;
}

void PresentCardView::supportEMVCtls(bool support) {
	this->supportsEMVCtls = support;
}


void PresentCardView::prepareContent() {
	char tmp[5];
	JSObject jsobj;
	int i=0;

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["bttn_cancel"]="Cancel";

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	if(this->supportsMSR) {
		jsobj[i]("key")="swipe";
		i++;
	}

	if(this->supportsEMVCt) {
		jsobj[i]("key")="chip";
		i++;
	}

	if(this->supportsEMVCtls) {
		jsobj[i]("key")="tap";
		i++;
	}

	values["select_card_technology"] = jsobj.dump();
}


BaseView::VIEW_RESULT PresentCardView::show(int *uiResult, vfigui::uiAsyncCallback cb) {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	this->uiId = uiInvokeURLAsync(this->values, this->htmlTemplate, cb, (void*)uiResult);
	return OK;
}

void PresentCardView::release ()
{	
	uiInvokeCancel(this->uiId );
}


