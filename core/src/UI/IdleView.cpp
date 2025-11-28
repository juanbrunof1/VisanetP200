// related header --------------------------------------------------------------------------------------
#include "IdleView.h"
#include <stdio.h>
#include "string.h"
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
#include <evt/libevt.h>
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
#include "../Application/Events.h"
#include "InputView.h"
#include "../Utils/utils.h"
#include "../UI/MenuView.h"

using namespace core;
using namespace vfigui;

IdleView::IdleView() {
	this->setHtmlTemplate("IdleView.html");
	this->supportsMSR = true;
	this->supportsEMVCt = true;
	this->supportsEMVCtls = false;
	this->uiId = 0;
}

void IdleView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void IdleView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

void IdleView::supportMSR(bool support) {
	this->supportsMSR = support;
}

void IdleView::supportEMVCt(bool support) {
	this->supportsEMVCt = support;
}

void IdleView::supportEMVCtls(bool support) {
	this->supportsEMVCtls = support;
}


void IdleView::prepareContent() {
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


BaseView::VIEW_RESULT IdleView::show(int *result) {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	this->uiId = uiInvokeURLAsync(this->values, this->htmlTemplate, &this->uiAsyncCall_CB, (void*)result);
	return OK;
}


void IdleView::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) {
	int *result = (int*) data;
	*result = uidata.result();
}


void IdleView::release ()
{
	uiInvokeCancel(this->uiId );
}


