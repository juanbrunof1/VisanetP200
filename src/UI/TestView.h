/*
 * TestView.h
 *
 *  Created on: 2/6/2017
 *      Author: RaudiS1
 */

#ifndef SRC_UI_TESTVIEW_H_
#define SRC_UI_TESTVIEW_H_
// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief TestView
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  02-06-2017
 */
class TestView : public core::BaseView {
	public:

	TestView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		virtual VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;

};


#endif /* SRC_UI_TESTVIEW_H_ */
