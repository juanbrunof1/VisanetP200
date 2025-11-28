#ifndef SRC_UI_RANGEVIEW_H_INCLUDED
#define SRC_UI_RANGEVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <list>
// forward declarations -------------------------------------------------------------------------------------
 #include <bits/stringfwd.h>

/**
 *  @brief Class Range For Move Between Ranges Of Input Values
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  30-1-2017
 */

class RangeInputView : public core::BaseView {
	public:

		RangeInputView();
		/**
		 * @brief Set body title value
		 *
		 * @param title
		 */
		void setBodyTitle(std::string title);
		/**
		 * @brief Set body message value
		 *
		 * @param message
		 */
		void setBodyMessage(std::string message);
		/**
		 *
		 * @return
		 */
		virtual VIEW_RESULT show();


		/**
		 * @brief Add new option for range
		 * @param value  - new value
		 *
		 * @example
		 *     |0%|20%|50%|80%|*100%
		 *     |red|blue|*green|black|white
		 */
		void addOption(std::string value);

		/**
		 * @brief Return selection value
		 * @see  method addOption
		 * @return value
		 */
		std::string getOption();

		/**
		 * @brief Set active options for default
		 * @see  method addOption
		 * @return value
		 */
		void setActiveOption(std::string value);

		/**
		 * @brief Set timeout for show view
		 *
		 * @param timeOut	- timeOut value (-1 Infinite Timeout)
		 *
		 */
		void setInputTimeOut(int timeOut = -1);

	private:
		int timeOut;
		std::string bodyTitle;
		std::string bodyMessage;
		std::list<std::string> rangeItems;
		unsigned int currentPage;

		void prepareOption();
		virtual void prepareContent();
		bool nextPageAvailable();
		bool prevPageAvailable();


};


#endif
