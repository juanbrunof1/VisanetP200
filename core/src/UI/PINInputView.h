#ifndef CORE_UI_PININPUTVIEW_H_INCLUDED
#define CORE_UI_PININPUTVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class PINInputView : public BaseView {
	public:
		PINInputView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void setInputMinLen(unsigned char minLen);
		void setInputMaxLen(unsigned char maxLen);
		void setInputMaskChar(char mask);
		void setInputMask(std::string mask);


	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;
		unsigned char minLen;
		unsigned char maxLen;
		char maskChar;
		std::string mask;
};

}

#endif
