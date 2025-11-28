#ifndef SRC_UI_REMOVECARDVIEW_H_INCLUDED
#define SRC_UI_REMOVECARDVIEW_H_INCLUDED

// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <list>
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief RemoveCardView For Chips Sale
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  21-04-2017
 */


class RemoveCardView : public core::BaseView {
	public:

		RemoveCardView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		virtual VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;

};


#endif
