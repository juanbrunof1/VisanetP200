#ifndef CORE_UI_SPLASHVIEW_H_INCLUDED
#define CORE_UI_SPLASHVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class SplashView : public BaseView {
	public:

		SplashView();
		void setBodyTitle(std::string title);
		void setProgress(unsigned char progress);
		virtual VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		unsigned char progress;

};

}
#endif
