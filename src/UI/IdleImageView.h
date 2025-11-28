#ifndef SRC_UI_IDLEIMAGEVIEW_H_
#define SRC_UI_IDLEIMAGEVIEW_H_

// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <Application/Context.h>
#include <list>
#include "IdleView.h"
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief IdleImageView
 *
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  20-10-2017
 */


class IdleImageView : public core::BaseView {
	public:

	IdleImageView();
		void setBodyTitle(std::string title);
		VIEW_RESULT show();
		VIEW_RESULT showAsync(MinMsgQueue<int>& queue);
		void abort();

	private:
		virtual void prepareContent();
		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata);
		int timeoutShowImage;

		std::list<std::string> imageList;
		std::list<std::string>::iterator currentImageList;
		void nextImage();
		void prevImage();
		std::string currentImage();
		bool isShow;
};

#endif /* SRC_UI_IDLEIMAGEVIEW_H_ */
