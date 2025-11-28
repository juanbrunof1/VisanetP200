/*
 * IdleVideoView.cpp
 *
 *  Created on: 29/5/2017
 *      Author: RaudiS1
 */

#include "IdleVideoView.h"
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
#include "../VSApplication.h"
#include "../WorkflowIDs.h"

using namespace core;
using namespace vfigui;

IdleVideoView::IdleVideoView() {
	this->setHtmlTemplate("IdleVideoView.html");
	OpenDir::read_directory("/home/usr1/www/240x320C21N/Videos",".avi", this->playList);
	this->currentInPlayList = this->playList.begin();
	isShow = true;
}

void IdleVideoView::abort() {
	if(this->trxID){
		uiInvokeCancel(this->trxID );
	}

	/*if(!this->playList.empty()){
		mplayer_stopall();
	}*/
}

void IdleVideoView::prepareContent() {
	values["video_src"] = this->inPlayList();
}

IdleVideoView::VIEW_RESULT IdleVideoView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->nextInPlayList();
	this->prepareContent();

	int result = uiInvokeURL(this->values, this->htmlTemplate);
	return  (VIEW_RESULT) result;
}


IdleVideoView::VIEW_RESULT IdleVideoView::showAsync(MinMsgQueue<int>& queue) {
	if(this->htmlTemplate.empty()) return ERROR;
	this->nextInPlayList();
	this->prepareContent();
//jbf tempo 	mplayer_videoDoubleBuffer(0); // Disable Double Buffer
                mplayer_videoDoubleBuffer(0); // Disable Double Buffer

	this->trxID = uiInvokeURLAsync(this->values, this->htmlTemplate, &IdleVideoView::uiAsyncCall_CB, &queue);
	return OK;
}

void IdleVideoView::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) {
	MinMsgQueue<int> *queue = (MinMsgQueue<int> *)data;
	if(type==UI_CB_RESULT) {
		queue->send(uidata.result());
	}
}

std::string IdleVideoView::inPlayList(){
	return !this->playList.empty() ? this->currentInPlayList.operator *() : "";
}
void IdleVideoView::nextInPlayList(){
	this->currentInPlayList++;
	if (this->currentInPlayList == this->playList.end()){
		this->currentInPlayList = this->playList.begin();
	}
}

void IdleVideoView::prevInPlayList(){
	if (this->currentInPlayList == this->playList.begin()){
		this->currentInPlayList = this->playList.end();
	}
	this->currentInPlayList--;
}
