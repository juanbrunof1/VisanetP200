/*
 * InputViewBinInfoVN.h
 *
 *  Created on: 10/7/2017
 *      Author: ArielG3
 */

#ifndef SRC_UI_INPUTVIEWBININFO_H_
#define SRC_UI_INPUTVIEWBININFO_H_

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>

class InputViewBinInfo : public core::BaseView {
public:
	typedef enum {
		TEXT,
		NUMERIC,
		PASSWORD,
		PIN,
		MASKED,
		DATE
		// TODO: VER QUE OTROS HAY
	} InputTypes;

	InputViewBinInfo();
	void setBodyTitle(std::string title);
	void setBodyMessage(std::string message);
	void setInputType(InputTypes inputType);
	void setAllowedChars(std::string chars);
	void setPlaceHolder(std::string inputPlaceHolder);
	void setNumberPrecision(unsigned char precision);
	void setInputPrefixText(std::string prefix);
	void setInputMinLen(unsigned char minLen);
	void setInputMaxLen(unsigned char maxLen);
	void setInputMaskChar(char mask);
	void setInputMask(std::string mask);
	void showPasswordIcon();
	void setInputText(std::string text);
	void setReadOnly(bool read);
	/**
	 * @brief Set timeout for show view
	 *
	 * @param timeOut	- timeOut value (-1 Infinite Timeout)
	 *
	 */
	void setInputTimeOut(int timeOut = -1);

protected:
	virtual void prepareContent();

	std::string bodyTitle;
	std::string bodyMessage;
	InputTypes inputType;
	unsigned char numberPrecision;
	std::string inputPrefixText;
	std::string inputPlaceHolder;
	unsigned char minLen;
	unsigned char maxLen;
	char maskChar;
	std::string mask;
	std::string readOnly;
	std::string diableButton;
	std::string diableButton2;
	int timeOut; //JRS  04/04/2017
};



#endif /* SRC_UI_InputViewBinInfo_H_ */
