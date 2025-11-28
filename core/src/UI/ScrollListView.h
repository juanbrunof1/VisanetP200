#ifndef CORE_UI_SCROLLLISTVIEW_H_INCLUDED
#define CORE_UI_SCROLLLISTVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <list>
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

#define PARENT_MENU 1;
#define NEXT_PAGE_MENU 2;
#define PREV_PAGE_MENU 4;

namespace core {

class ScrollListView : public BaseView {
	public:

		ScrollListView();
		void addSelectOption(std::string label, int key);
		virtual VIEW_RESULT show();
		void enableButtonOK(bool enabled);
		void enableButtonCancel(bool enabled);
		std::string getSelectOptionLabel(int key);

	private:
		class SelectOption {
			public:
				SelectOption(std::string label, int key) : label(label), key(key) {}
				std::string label;
				int key;
		};

		void preparePage();
		virtual void prepareContent();
		std::list <SelectOption> selectItems;
		unsigned int maxItemsPerPage;
		unsigned int currentPage;
		bool nextPageAvailable();
		bool prevPageAvailable();
		bool enabledButtonOK;
		bool enabledButtonCancel;
		void processNavEnability();

};

}
#endif

