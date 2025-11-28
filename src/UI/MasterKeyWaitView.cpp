/*
 * WelcomeView.cpp
 *
 *  Created on: 29/5/2017
 *      Author: RaudiS1
 */

#include "MasterKeyWaitView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

MasterKeyWaitView::MasterKeyWaitView() {
	this->setHtmlTemplate("MasterKeyWaitView.html");
}

void MasterKeyWaitView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void MasterKeyWaitView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

void MasterKeyWaitView::prepareContent() {
	values["header_title"] = this->bodyTitle;
	values["body_header"] = this->bodyMessage;
}


MasterKeyWaitView::VIEW_RESULT MasterKeyWaitView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	uiInvokeURL(this->values, this->htmlTemplate);
	return OK;
}

