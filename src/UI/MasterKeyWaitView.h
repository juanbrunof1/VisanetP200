#ifndef SRC_UI_MASTERKEYWAITVIEW_H_
#define SRC_UI_MASTERKEYWAITVIEW_H_

// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <list>
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief Master Key Wait View
 *
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  17-07-2017
 */


class MasterKeyWaitView : public core::BaseView {
	public:

		MasterKeyWaitView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		virtual VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;

};

#endif /* SRC_UI_WELCOMEVIEW_H_ */
