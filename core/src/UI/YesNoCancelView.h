#ifndef CORE_UI_YESNOCANCEL_H_INCLUDED
#define CORE_UI_YESNOCANCEL_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class YesNoCancelView : public BaseView {
	public:

		YesNoCancelView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		virtual VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;
};

}

#endif
