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

class YesNoCancelMultiMessageView : public core::BaseView {
	public:

		YesNoCancelMultiMessageView();
		void setBodyTitle(std::string title);
		void addBodyMessage(std::string caption, std::string value);
		virtual VIEW_RESULT show();
		void setTimeOut(int timeOut);

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::list< std::pair<std::string, std::string> > bodyMessages;
		int timeOut;
};


#endif
