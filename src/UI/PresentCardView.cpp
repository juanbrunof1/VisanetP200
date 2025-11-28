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
	this->supportsEMVCtls = false;
	this->supportsManual = false;

	// Formula XPos = RealXPosByTerminal - WithImage/2;
	// Formula YPos = RealYPosByTerminal - HeightImage/2;
	// Example For "MX925"
	// RealXPosByTerminal 	| RealYPosByTerminal	 = 360 | 230
	// WithImage 			| HeightImage 			 = 177 | 128
	// XPos      			| YPos					 = 272 | 166

	this->card_tap_xpos = 272;
	this->card_tap_ypos = 166;
	this->ctls_led_on = 0;
	this->timeOut = 30000;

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

void PresentCardView::supportManual(bool support){
	this->supportsManual = support;
}

void PresentCardView::setCtlsLedOn(int ctls_led_on){
	this->ctls_led_on = ctls_led_on;
}

void PresentCardView::setCtlsLedOff(){
	this->ctls_led_on = 0;
}

void PresentCardView::setTimeOut(int timeOut){
	this->timeOut = timeOut;
}


void PresentCardView::addSchemes(std::string scheme){
	this->schemes.push_back(scheme);
}
void PresentCardView::prepareContent() {
	char tmp[5];
	JSObject jsobjCardTechnology;
	JSObject jsobjSchemes;
	int i=0;

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["bttn_cancel"]="Cancel";
	values["ctls_enability"]="disabled";


	sprintf(tmp, "%d", this->ctls_led_on);
	values["ctls_led_on"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;

	sprintf(tmp, "%d", this->card_tap_xpos);
	values["card_tap_xpos"]=tmp;

	sprintf(tmp, "%d", this->card_tap_ypos);
	values["card_tap_ypos"]=tmp;

#if defined(_MX925) || defined(_P400)
	if(this->supportsManual){
		jsobjCardTechnology[i]("key")="manual";
		i++;
	}

	if(this->supportsEMVCtls) {
		jsobjCardTechnology[i]("key")="tap";
			values["ctls_enability"]="";
			i++;
	}

	if(this->supportsEMVCt) {
		jsobjCardTechnology[i]("key")="chip";
		i++;
	}

	if(this->supportsMSR) {
		jsobjCardTechnology[i]("key")="swipe";
		i++;
	}
#elif _P200
	if(this->supportsEMVCt) {
		jsobjCardTechnology[i]("key")="chip";
		i++;
	}

	if(this->supportsEMVCtls) {
		jsobjCardTechnology[i]("key")="tap";
			values["ctls_enability"]="";
			i++;
	}

	if(this->supportsMSR) {
		jsobjCardTechnology[i]("key")="swipe";
		i++;
	}
#endif

	values["select_card_technology"] = jsobjCardTechnology.dump();

	sprintf(tmp, "%d", ( (int)this->timeOut));values["input_timeout"]=tmp;

	for(i = 0; i < this->schemes.size(); i++){
		jsobjSchemes[i]("key") = this->schemes[i];

	}
	values["select_ctls_schemes"] = jsobjSchemes.dump();

}


PresentCardView::VIEW_RESULT PresentCardView::show(int *uiResult, vfigui::uiAsyncCallback cb) {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	this->trxID = uiInvokeURLAsync(this->values, this->htmlTemplate, cb, (void*)uiResult);
	//LOGF_TRACE("uiResult = %d", uiResult);
	return OK;
}

PresentCardView::VIEW_RESULT PresentCardView::show(){
	return BaseView::show();
}

PresentCardView::VIEW_RESULT PresentCardView::abort(){
	uiInvokeCancelAsync(trxID);
	LOGF_TRACE("ABORT UI %d", this->trxID);
	return OK;

}

