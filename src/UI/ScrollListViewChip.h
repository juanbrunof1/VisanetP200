// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
#include <UI/BaseView.h>
#include <list>


class ScrollListViewChip : public core::BaseView {
	public:

	ScrollListViewChip();
		void addSelectOption(std::string label, int key);
		virtual VIEW_RESULT show();
		void enableButtonOK(bool enabled);
		void enableButtonCancel(bool enabled);
		std::string getSelectOptionLabel(int key);
		void setTimeOut(int timeOut);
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
		int timeOut;


};


