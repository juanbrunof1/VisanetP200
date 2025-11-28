#include "BrandingImageView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
#include "../Utils/OpenDir.h"
#include "../Thread/Thread.h"
#include "../TransactionData.h"
//jbf tempo #include <svcmgr/svc_mplayer.h>
#include <svcmgr/svc_mplayer.h>

using namespace core;
using namespace vfigui;

BrandingImageView::BrandingImageView() {
	this->setHtmlTemplate("BrandingMcImageView.html");

}


void BrandingImageView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void BrandingImageView::setTimeOut(int timeOut) {
	this->timeOut = timeOut;
}

void BrandingImageView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}
void BrandingImageView::setVideo(std::string video) {
	this->displayVideo = video;
}


void BrandingImageView::prepareContent() {
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["display_video"] = this->displayVideo;
}

BrandingImageView::VIEW_RESULT BrandingImageView::show() {
	this->prepareContent();
	return  BaseView::show();
}

