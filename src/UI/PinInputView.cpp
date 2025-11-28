// related header --------------------------------------------------------------------------------------
#include "PinInputView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

PinInputView::PinInputView() {
	this->setHtmlTemplate("PinInputView.html");
	this->minLen = 0;
	this->maxLen = 0;
}

void PinInputView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void PinInputView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}


void PinInputView::setInputMinLen(unsigned char minLen) {
	this->minLen = minLen;
}

void PinInputView::setInputMaxLen(unsigned char maxLen) {
	this->maxLen = maxLen;
}

void PinInputView::setInputMaskChar(char mask) {
	this->maskChar = mask;
}

void PinInputView::setInputMask(std::string mask) {
	this->mask = mask;
}




void PinInputView::prepareContent() {
	char tmp[50];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["bttn_enter"]="Enter";					//TODO: Implementar catálogo
	values["bttn_cancel"]="Cancel";



    //sprintf(tmp, "%d", this->minLen); values["input_minlength"] = tmp;
    sprintf(tmp, "%d", this->maxLen); values["input_maxlength"] = tmp;

    if(this->maskChar) {
		memset(tmp, 0, sizeof(tmp));
		memset(tmp, this->maskChar, this->maxLen);
		values["input_mask"] = tmp;
    }
    else
    	values["input_mask"] = this->mask;

	sprintf(tmp, "%d", (int)BaseView::OK); values["ret_code_enter"]=tmp;
	sprintf(tmp, "%d", (int)BaseView::CANCEL); values["ret_code_cancel"]=tmp;
	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);	values["ret_code_timeout"]=tmp;

}

