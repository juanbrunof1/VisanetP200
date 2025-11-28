#ifndef SRC_UI_SIGNATUREVIEW_H_INCLUDED
#define SRC_UI_SIGNATUREVIEW_H_INCLUDED


// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>

class SignatureView : public core::BaseView {
	public:
		SignatureView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;

};

#endif
