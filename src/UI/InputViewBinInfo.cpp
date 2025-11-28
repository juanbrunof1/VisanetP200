/*
 * InputViewBinInfo.cpp
 *
 *  Created on: 10/7/2017
 *      Author: ArielG3
 */

#include <stdio.h>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>

#include "InputViewBinInfo.h"
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

InputViewBinInfo::InputViewBinInfo() {
	this->setHtmlTemplate("TextInputViewTablaBin.html");
	this->inputType = TEXT;
	this->numberPrecision = 0;
	this->minLen = 1;
	this->values.clear();
	this->maxLen = 6;
	this->inputPrefixText="";
	this->mask="*";
	this->maskChar = '*';
	this->timeOut = 30; //JRS  04/04/2017 DEFAULT 30 Segundos
}

void InputViewBinInfo::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void InputViewBinInfo::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

void InputViewBinInfo::setInputType(InputTypes inputType) {
	this->inputType = inputType;
}

void InputViewBinInfo::setAllowedChars(std::string chars) {
	this->allowedChars = chars;
}

void InputViewBinInfo::setNumberPrecision(unsigned char precision) {
	this->numberPrecision = precision;
}

void InputViewBinInfo::setInputPrefixText(std::string prefix) {
	this->inputPrefixText = prefix;
}

void InputViewBinInfo::setInputMinLen(unsigned char minLen) {
	this->minLen = minLen;
}

void InputViewBinInfo::setInputMaxLen(unsigned char maxLen) {
	this->maxLen = maxLen;
}

void InputViewBinInfo::setInputMaskChar(char mask) {
	this->maskChar = mask;
}

void InputViewBinInfo::setInputMask(std::string mask) {
	this->mask = mask;
}

void InputViewBinInfo::setPlaceHolder(std::string inputPlaceHolder){
	this->inputPlaceHolder = inputPlaceHolder;
}

void InputViewBinInfo::showPasswordIcon() {
	this->setHtmlTemplate("PasswordView.html");
}

void InputViewBinInfo::setReadOnly(bool read) {
	if(read){
		this->readOnly = "readonly";
		this->diableButton="";
		this->diableButton2="disabled";
	}else{this->readOnly = "";
	this->diableButton="disabled";
	this->diableButton2="";}
	
}

void InputViewBinInfo::setInputText(std::string text) {
	

/*	
	if (found!=std::string::npos) {
		values["input_field"] = text.substr(0,found);
		textSub = text.substr(0,found);
		LOGF_TRACE("InputViewBinInfo     text = %s", textSub.c_str());
	}
  
  std::size_t found2=text.substr(found+1).find('|');
 if (found2!=std::string::npos) {
  values["input_field2"] = text.substr(found+1,found2);
  LOGF_TRACE("InputViewBinInfo     text = %s", text.substr(found+1,found2).c_str());
 }    

  values["input_field3"] = text.substr(found2+8,text.length()-1);
  LOGF_TRACE("InputViewBinInfo     found at = %d,%d", found2+1,text.length()-1);
*/
if(text==""){
	values["input_field"]="";
	values["input_field2"]="";
	values["input_field3"]="";
}else{

		std::size_t found=text.find('|');
		std::string textSub="";
		LOGF_TRACE("InputViewBinInfo     text = %s", text.c_str());
	

	if (found!=std::string::npos) {
		values["input_field"] = text.substr(0,found);
		textSub = text.substr(0,found);
		LOGF_TRACE("InputViewBinInfo     text = %s", textSub.c_str());
  
		std::size_t found2=text.substr(found+1).find('|');
		if (found2!=std::string::npos) {
			values["input_field2"] = text.substr(found+1,found2);
			LOGF_TRACE("InputViewBinInfo     text = %s", text.substr(found+1,found2).c_str());
			textSub = text.substr(0,found);
			//-values["input_field3"] = text.substr(found2+8,text.length()-1);
			if (found+found2+2 < text.length()-1) {
				values["input_field3"] = text.substr(found+found2+2,text.length()-1);
			}
			//LOGF_TRACE("InputViewBinInfo     found at = %d,%d", found2+1,text.length()-1);
  
		}    

	}
}
	  
}


//JRS  04/04/2017
void InputViewBinInfo::setInputTimeOut(int timeOut) {
	this->timeOut = timeOut;
}


void InputViewBinInfo::prepareContent() {
	char tmp[50];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["body_message"] = this->bodyMessage;
	values["bttn_enter"]="Enter";					//TODO: Implementar catálogo
	values["bttn_cancel"]="Cancel";
	values["var_readonly"] = this->readOnly;
	values["var_disablebutton"] = this->diableButton;
	values["var_disablebutton2"] = this->diableButton2;
	values["input_size"] = 6;
	values["input_size2"] = 12;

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
		memset(tmp, this->maskChar, this->maxLen*2);
		values["input_mask2"] = tmp;
		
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

