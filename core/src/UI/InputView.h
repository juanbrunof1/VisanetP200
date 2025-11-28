#ifndef CORE_UI_INPUTVIEW_H_INCLUDED
#define CORE_UI_INPUTVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class InputView : public BaseView {
	public:
		typedef enum {
			TEXT,
			NUMERIC,
			PASSWORD,
			PIN,
			MASKED
			// TODO: VER QUE OTROS HAY
		} InputTypes;

		InputView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void setInputType(InputTypes inputType);
		void setAllowedChars(std::string chars);
		void setNumberPrecision(unsigned char precision);
		void setInputPrefixText(std::string prefix);
		void setInputMinLen(unsigned char minLen);
		void setInputMaxLen(unsigned char maxLen);
		void setInputMaskChar(char mask);
		void setInputMask(std::string mask);
		void showPasswordIcon();
		void setInputText(std::string text);
		void setInputTimeOut(unsigned char timeOut);

	protected:
		virtual void prepareContent();

		std::string bodyTitle;
		std::string bodyMessage;
		InputTypes inputType;
		unsigned char numberPrecision;
		std::string inputPrefixText;
		unsigned char minLen;
		unsigned char maxLen;
		char maskChar;
		std::string mask;
		unsigned char timeOut; //JRS  04/04/2017
};

}

#endif
