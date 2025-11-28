#ifndef SRC_UI_PRESENTCARDVIEW_H_INCLUDED
#define SRC_UI_PRESENTCARDVIEW_H_INCLUDED

// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <vector>
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief Duplicated PresentCardView Class For Layer 8 Restriction
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  21-04-2017
 */

class PresentCardView : public core::BaseView {
	public:

		PresentCardView();
		VIEW_RESULT show();
		VIEW_RESULT show(int *uiResult, vfigui::uiAsyncCallback cb=0);
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void supportMSR(bool support);
		void supportEMVCt(bool support);
		void supportEMVCtls(bool support);
		void supportManual(bool support);
		void setCtlsLedOn(int ctls_led_on = 1);
		void setCtlsLedOff();
		void setTimeOut(int timeOut);
		void addSchemes(std::string scheme);
		VIEW_RESULT abort();
	private:
		virtual void prepareContent();

		std::string bodyTitle;
		std::string bodyMessage;
		bool supportsMSR;
		bool supportsEMVCt;
		bool supportsEMVCtls;
		bool supportsManual;
		int card_tap_xpos;
		int card_tap_ypos;
		int ctls_led_on;
		int timeOut;
		std::vector<std::string> schemes;


};

#endif

