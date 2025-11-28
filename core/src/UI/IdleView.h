#ifndef CORE_UI_IDLEVIEW_H_INCLUDED
#define CORE_UI_IDLEVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core {

class IdleView : public BaseView {
	public:

		IdleView();

		virtual VIEW_RESULT show(int *result);
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void supportMSR(bool support);
		void supportEMVCt(bool support);
		void supportEMVCtls(bool support);
		void release ();

	private:
		virtual void prepareContent();
		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata);
		std::string bodyTitle;
		std::string bodyMessage;
		bool supportsMSR;
		bool supportsEMVCt;
		bool supportsEMVCtls;
		int  uiId;


};

}
#endif

