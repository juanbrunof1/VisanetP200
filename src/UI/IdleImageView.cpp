#include "IdleImageView.h"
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

IdleImageView::IdleImageView() {
	this->setHtmlTemplate("IdleImageFullScreenView.html");

	#ifdef _P200
		OpenDir::read_directory("/home/usr1/www/240x320C21N/Slider",".png", this->imageList);
	#elif _P400
		OpenDir::read_directory("/home/usr1/www/320x480C15T/Slider",".png", this->imageList);
	#elif _MX925
		OpenDir::read_directory("/home/usr1/www/800x480C13T/Slider",".png", this->imageList);
	#endif

	this->currentImageList = this->imageList.begin();
	this->isShow = true;
	this->timeoutShowImage = 5000;
}

void IdleImageView::abort() {
	uiInvokeCancel(this->trxID );
	//jbf tempo mplayer_stopall();
	       mplayer_stopall();	
}

void IdleImageView::prepareContent() {
	char str[8];
	sprintf(str, "%d", this->timeoutShowImage);
	values["view_timeout"] = str;
	values["img_src_current"] = this->currentImage();
}

IdleImageView::VIEW_RESULT IdleImageView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	this->nextImage();
	int result = uiInvokeURL(this->values, this->htmlTemplate);
	return  (VIEW_RESULT) result;
}


IdleImageView::VIEW_RESULT IdleImageView::showAsync(MinMsgQueue<int>& queue) {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	this->nextImage();
	this->trxID = uiInvokeURLAsync(this->values, this->htmlTemplate, &IdleImageView::uiAsyncCall_CB, &queue);
	return OK;
}

void IdleImageView::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) {
	MinMsgQueue<int> *queue = (MinMsgQueue<int> *)data;
	if(type==UI_CB_RESULT)
		queue->send(uidata.result());

}

std::string IdleImageView::currentImage(){
	return !this->imageList.empty() ? this->currentImageList.operator *() : "";
}


void IdleImageView::nextImage(){
	this->currentImageList++;
	if (this->currentImageList == this->imageList.end()){
		this->currentImageList = this->imageList.begin();
	}
}

void IdleImageView::prevImage(){
	if (this->currentImageList == this->imageList.begin()){
		this->currentImageList = this->imageList.end();
	}
	this->currentImageList--;
}
