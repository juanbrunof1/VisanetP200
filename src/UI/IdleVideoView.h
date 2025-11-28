/*
 * WelcomeView.h
 *
 *  Created on: 29/5/2017
 *      Author: RaudiS1
 */

#ifndef SRC_UI_IDLEVIDEOVIEW_H_
#define SRC_UI_IDLEVIDEOVIEW_H_

// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <Application/Context.h>
#include <list>
#include "../Thread/MinMsgQueue.h"
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief IdleVideoView
 *
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  29-05-2017
 */


class IdleVideoView : public core::BaseView {
	public:

		IdleVideoView();
		VIEW_RESULT show();
		VIEW_RESULT showAsync(MinMsgQueue<int>& queue);
		void abort();

	private:
		virtual void prepareContent();
		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata);
		std::string bodyTitle;
		std::string bodyMessage;

		std::list<std::string> playList;
		std::list<std::string>::iterator currentInPlayList;
		void nextInPlayList();
		void prevInPlayList();
		std::string inPlayList();
		bool isShow;
};

#endif /* SRC_UI_WELCOMEVIEW_H_ */
