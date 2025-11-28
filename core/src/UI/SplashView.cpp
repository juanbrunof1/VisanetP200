// related header --------------------------------------------------------------------------------------
#include "SplashView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

SplashView::SplashView() {
	this->setHtmlTemplate("SplashView.html");
	this->progress = 0;
}

void SplashView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void SplashView::setProgress(unsigned char progress) {
	this->progress = progress;
}

void SplashView::prepareContent() {
	char tmp[5];
	sprintf(tmp, "%d", this->progress);
	values["body_header"] = this->bodyTitle;
	values["splash_progress"] = tmp;
}

BaseView::VIEW_RESULT SplashView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	uiInvokeURLAsync(this->values, this->htmlTemplate);
	return OK;
}
