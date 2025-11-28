/*
 * TestView.cpp
 *
 *  Created on: 2/6/2017
 *      Author: RaudiS1
 */

#include "TestView.h"

// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

TestView::TestView() {
	this->setHtmlTemplate("TestView.html");
}

void TestView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void TestView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}



void TestView::prepareContent() {
	char tmp[5];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;

	sprintf(tmp, "%d", (int)BaseView::OK);
	values["ret_code_enter"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

}

TestView::VIEW_RESULT TestView::show() {
	this->prepareContent();
	return BaseView::show();
}
