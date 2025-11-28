#ifndef CORE_UI_WAITVIEW_H_INCLUDED
#define CORE_UI_WAITVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class WaitView : public BaseView {
	public:

		WaitView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		virtual VIEW_RESULT show();
		void cancel();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;

};

}
#endif
