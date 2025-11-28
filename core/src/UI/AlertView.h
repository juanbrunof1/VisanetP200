#ifndef CORE_UI_ALERTVIEW_H_INCLUDED
#define CORE_UI_ALERTVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class AlertView : public BaseView {
	public:
		typedef enum {
			TYPE_OK,
			TYPE_WARNING,
			TYPE_ERROR,
			TYPE_INFO,
			TYPE_YES_NO
		} ALERT_VIEW_TYPE;

		AlertView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void setInputTimeOut(unsigned char timeOut);
		virtual VIEW_RESULT show(ALERT_VIEW_TYPE alertViewType);

	protected:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;
		ALERT_VIEW_TYPE alertViewType;
		unsigned char timeOut; //JRS  04/04/2017

};

}

#endif
