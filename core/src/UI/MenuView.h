#ifndef CORE_UI_MENUVIEW_H_INCLUDED
#define CORE_UI_MENUVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

#define PARENT_MENU 1;
#define NEXT_PAGE_MENU 2;
#define PREV_PAGE_MENU 4;

namespace core {

class MenuView : public BaseView {
	public:

		MenuView();
		//VIEW_RESULT show();
		VIEW_RESULT showAsync();
		void abort();
		void addMenuItem(std::string label, int id, bool passProtected);
		void addMenuItem(std::string label, int id, bool passProtected, int parentID);
		void cleanMenu();
		void moveNextPage();
		void movePrevPage();
		void moveHomePage();
		void setPasswordOptions(std::string prompt, std::string password);
		void setRootTitle(std::string title);
		void clearMenu ();
		static time_t lastActivity;
	protected:

		class MenuItem {
			public:
				std::string label;
				int value;
				bool passProtected;
				std::vector<MenuItem> children;
		};

		std::vector<MenuItem> menuItems;
		std::string passwordPrompt;
		std::string password;
		std::string rootTitle;


		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata);
		void preparePage();
		virtual void prepareContent();

		unsigned int maxItemsPerPage;
		unsigned int currentPage;
		bool nextPageAvailable();
		bool prevPageAvailable();

		MenuItem* findMenuItem(std::vector<MenuItem>* menuItems, int menuItemID, bool recursively);
		std::vector<MenuItem>* getMenuChildren(std::vector<MenuItem>* menuItems, int parentMenuID);
		bool isParentMenu(int menuItemID);
		MenuItem* currentParentMenu;
		std::vector<MenuItem>* currentMenuItems;		//Point to root elements or parent->children

		bool verifyPassword(std::string viewTitle);

		void clearAllMenus (std::vector<MenuItem>* currentMenuItms);
		void processNavEnability();
};

}
#endif
