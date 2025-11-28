#ifndef CORE_UI_PRESENTCARDVIEW_H_INCLUDED
#define CORE_UI_PRESENTCARDVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class PresentCardView : public BaseView {
	public:

		PresentCardView();
		virtual VIEW_RESULT show(int *uiResult, vfigui::uiAsyncCallback cb=0);
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void supportMSR(bool support);
		void supportEMVCt(bool support);
		void supportEMVCtls(bool support);
		void release ();

	private:
		virtual void prepareContent();

		std::string bodyTitle;
		std::string bodyMessage;
		bool supportsMSR;
		bool supportsEMVCt;
		bool supportsEMVCtls;
		int  uiId;


};

}
#endif

