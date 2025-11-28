/*
 * InputView.cpp
 *
 *  Created on: 10/7/2017
 *      Author: ArielG3
 */

#include <stdio.h>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>

#include "InputView.h"
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

InputView::InputView() {
	this->setHtmlTemplate("TextInputView.html");
	this->inputType = TEXT;
	this->numberPrecision = 0;
	this->minLen = 1;
	this->maxLen = 1;
	this->values.clear();
	this->inputPrefixText="";
	this->mask="*";
	this->maskChar = '*';
	this->timeOut = 30; //JRS  04/04/2017 DEFAULT 30 Segundos
}

void InputView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void InputView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

void InputView::setInputType(InputTypes inputType) {
	this->inputType = inputType;
}

void InputView::setAllowedChars(std::string chars) {
	this->allowedChars = chars;
}

void InputView::setNumberPrecision(unsigned char precision) {
	this->numberPrecision = precision;
}

void InputView::setInputPrefixText(std::string prefix) {
	this->inputPrefixText = prefix;
}

void InputView::setInputMinLen(unsigned char minLen) {
	this->minLen = minLen;
}

void InputView::setInputMaxLen(unsigned char maxLen) {
	this->maxLen = maxLen;
}

void InputView::setInputMaskChar(char mask) {
	this->maskChar = mask;
}

void InputView::setInputMask(std::string mask) {
	this->mask = mask;
}

void InputView::setPlaceHolder(std::string inputPlaceHolder){
	this->inputPlaceHolder = inputPlaceHolder;
}

void InputView::showPasswordIcon() {
	this->setHtmlTemplate("PasswordView.html");
}

void InputView::setInputText(std::string text) {
	values["input_field"] = text;
}


//JRS  04/04/2017
void InputView::setInputTimeOut(int timeOut) {
	this->timeOut = timeOut;
}


void InputView::prepareContent() {
	char tmp[50];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["bttn_enter"]="Enter";					//TODO: Implementar catálogo
	values["bttn_cancel"]="Cancel";

	switch(this->inputType) {
		case TEXT:
			values["input_type"] = "text";
			break;
		case NUMERIC:
			values["input_type"] = "number";
			break;
		case PASSWORD:
			values["input_type"] = "password";
			break;
		case MASKED:
			values["input_type"] = "mask";
			break;
		case DATE:
			values["input_type"] = "date";
			break;
	}


	sprintf(tmp, "%d", this->numberPrecision); values["input_precision"] = tmp;
    values["input_prefix"] = this->inputPrefixText;
    values["input_allowed_chars"] = this->allowedChars;
    values["input_placeholder"] = this->inputPlaceHolder;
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

	memset(tmp,0,sizeof(tmp));
	this->timeOut > 0	? sprintf(tmp,  "%dms" , ( (int)this->timeOut * 1000))
						: sprintf(tmp,  "%d" , -1 );
	values["input_timeout"]=tmp;


}
