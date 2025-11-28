#ifndef SRC_UI_VALUESCROLLBINVIEW_H_
#define SRC_UI_VALUESCROLLBINVIEW_H_
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <list>
// forward declarations -------------------------------------------------------------------------------------
 #include <bits/stringfwd.h>

/**
 *  @brief Class for show menu list with key,caption and value
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  15-03-2017
 */
class ValueScrollBinView: public core::BaseView {
	public:
		/**
		 * @brief Default class constructor
		 *
		 */
		ValueScrollBinView();
		/**
		 * @brief Add new selectable option in menu items
		 *
		 * @param label  - menu caption
		 * @param key    - menu key
		 * @param value  - value associated for item menu
		 */
		void addSelectOption(std::string label, int key, std::string value);
		/**
		 * @brief Update value in menu items
		 *
		 * @param key    - menu key
		 * @param value  - value associated for item menu
		 * @return success update
		 */
		 
		 
		void deleteOpcion(int key);
		void deleteVector();
		 
		bool update(int key, std::string value);

		/**
		 *
		 * @return
		 */
		virtual VIEW_RESULT show();
		/**
		 *
		 * @param enabled
		 */
		void enableButtonOK(bool enabled);
		/**
		 *
		 * @param enabled
		 */
		void enableButtonCancel(bool enabled);
		/**
		 *
		 * @param key
		 * @return label
		 */
		std::string getSelectOptionLabel(int key);

		/**
		 *
		 * @param key
		 * @return value
		 */
		std::string getSelectOptionValue(int key);


		/**
		 * @brief Set body title
		 *
		 * @param title		- value for body title
		 */
		void setBodyTitle(std::string title);

	private:
		class ValueSelectOption {
		public:
			/**
			 *
			 * @param label
			 * @param key
			 * @param value
			 */
			ValueSelectOption(std::string label, int key, std::string value) :
					label(label), key(key), value(value) {
			}
			std::string label;
			int key;
			std::string value;

		};

		void preparePage();
		virtual void prepareContent();
		std::vector<ValueSelectOption> selectItems;
		unsigned int maxItemsPerPage;
		unsigned int currentPage;
		bool nextPageAvailable();
		bool prevPageAvailable();
		bool enabledButtonOK;
		bool enabledButtonCancel;
		std::string bodyTitle;

};

#endif /* SRC_UI_VALUESCROLLBINVIEW_H_ */
