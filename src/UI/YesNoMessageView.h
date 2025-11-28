#ifndef SRC_UI_YESNOCANCEL_H_INCLUDED
#define SRC_UI_YESNOCANCEL_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
#include <list>
#include <utility>
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
// forward declarations --------------------------------------------------------------------------------
 #include <bits/stringfwd.h>

class YesNoMessageView : public core::BaseView {
	public:

		YesNoMessageView();
		void setBodyTitle(std::string title);
		void setHeaderTitle(std::string header);
		void setBodyMessage(std::string message);
		virtual VIEW_RESULT show();
		void setTimeOut(int timeOut);

	private:
		virtual void prepareContent();
		std::string bodyHeader;
		std::string bodyTitle;
		std::string bodyMessage;

		int timeOut;
};


#endif
