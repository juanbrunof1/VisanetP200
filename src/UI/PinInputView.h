#ifndef CORE_UI_PININPUTVIEW_H_INCLUDED
#define CORE_UI_PININPUTVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>

/**
 *  @brief PinInputView
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  06-06-2017
 */

class PinInputView : public core::BaseView {
	public:
		PinInputView();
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



#endif
