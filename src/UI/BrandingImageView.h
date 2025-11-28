#ifndef SRC_UI_BRANDINGIMAGEVIEW_H_
#define SRC_UI_BRANDINGIMAGEVIEW_H_

// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <Application/Context.h>
#include <list>
#include "IdleView.h"
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief BrandingImageView
 *
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  20-10-2017
 */


class BrandingImageView : public core::BaseView {
	public:
		BrandingImageView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void setVideo(std::string video);
		void setTimeOut(int timeOut);
		VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;
		std::string displayVideo;
		int timeOut;
};

#endif /* SRC_UI_BRANDINGIMAGEVIEW_H_ */
