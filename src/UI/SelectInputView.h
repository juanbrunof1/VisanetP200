#ifndef SRC_UI_SELECTVIEW_H_INCLUDED
#define SRC_UI_SELECTVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <map>
// forward declarations -------------------------------------------------------------------------------------
 #include <bits/stringfwd.h>

/**
 *  @brief Class for switch two options (TYPE1/TYPE2)
 *  @example (YES/NO)
 *  		 (ENABLE/DISABLE)
 *  		 (ACTIVE/INACTIVE)
 *
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  21-03-2017
 */

class SelectInputView : public core::BaseView {
	public:
		typedef enum {
			TRUE  = 1,
			FALSE = 2
		} SelectTypes;

		SelectInputView();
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
		 * @brief Set switch type value
		 *
		 * @param switchType
		 */
		void setSelectType(SelectTypes switchType);

		/**
		 * @brief Get switch type value selected
		 *
		 */
		SelectTypes getSelectType();

		/**
		 *
		 * @return
		 */
		virtual VIEW_RESULT show();


		/**
		 * @brief Add new selectable option for switch
		 *
		 * @param key    - key for option
		 * @param value  - value associated for key
		 *
		 * @example
		 *     1 - Yes | Enable  | True  | On
		 *     2 - No  | Disable | False | Off
		 */
		void addSelectOption(int key, std::string value);

		/**
		 * @brief Return selection value for key value
		 * @see  method addSelectOption
		 *
		 * @param key		- Key value
		 * @return value associated with key
		 */
		std::string getSelectOption(int key);

		/**
		 * @brief Set timeout for show view
		 *
		 * @param timeOut	- timeOut value (-1 Infinite Timeout)
		 *
		 */
		void setInputTimeOut(int timeOut = -1);
	private:

		std::map<int, std::string> selectItems;
		virtual void prepareContent();

		std::string bodyTitle;
		std::string bodyMessage;
		int timeOut;
		SelectTypes selectType;
};


#endif
