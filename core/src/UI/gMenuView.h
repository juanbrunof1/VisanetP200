#ifndef SRC_GMENU_VIEW_H_INCLUDED
#define SRC_GMENU_VIEW_H_INCLUDED


// c/c++ system headers --------------------------------------------------------------------------------
#include <string>

// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include "ipc/jsobject.h"



// project headers -------------------------------------------------------------------------------------
#include "Menuview.h"

using namespace vfiipc;
using namespace vfigui;


namespace core {


class gMenuView 
{
	public:

		typedef enum  {	SUCCESS = 0,
			 	 	 	EXIT = 1,
			 	 	 	CANCEL = -1,
			 	 	 	TIMEOUT = -2,
			 	 	 	FAILURE = -3,}  UI_RESULT;
		gMenuView();
		
		~gMenuView();

		//Daee 10/11/2016
		int inDrawMainMenu ( );
		int inDrawSubMenu (int parentMenuID);
		int inAddItemMenu (int parentMenuID , std::string title , int WfId , int isprotected);
		int inAddItemMenu (std::string title , int WfId , int isprotected);
		int inClearMenu ( );
		int inDisplayVideoInit ( );
		void setPasswordOptions(std::string prompt, std::string password); 		
		int showAsync( ); 
		int inSetIdleContent ( std::string key , std::string value);

		int movnextpage ( );
		int movprevpage ( );
		int movhomepage ( );
		
		void abort() ;		
	private:
		int trxID;	
		char idx[2];
		std::map<std::string ,vfigui::JSObject>  menu;
		std::string htmltemplate;
		vfihtml::stringmap values;
		std::string passwordPrompt;
		std::string password;
		MenuView menuView;
		int CurrentSubmenuId;
		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata); 
		bool verifyPassword(int id_main);	
		int inAddItemsSubmenus (int parentMenuID);
		
};

}
#endif
