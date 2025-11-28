#ifndef CORE_UI_BASEVIEW_H_INCLUDED
#define CORE_UI_BASEVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
// project headers -------------------------------------------------------------------------------------

namespace core {

class BaseView {
	public:
	typedef enum {
		OK			= 0,
		CANCEL		= -1,
		TIMEOUT		= -2,
		ERROR		= -3,
		PREV		= -4,			// previous page
		NEXT		= -5,			// next page
		BACK		= -6,			// back to parent menu
		KEY1		= 1,
		KEY2		= 2,
		KEY3 		= 3,
		KEY4 		= 4,
		KEY5 		= 5,
		KEY6 		= 6,
		KEY7 		= 7,
		KEY8 		= 8,
		KEY9 		= 9,
		KEY10 		= 10,
		KEY11		= 11,
		KEY12		= 12,
		KEY13 		= 13,
		KEY14 		= 14,
		KEY15 		= 15,
		KEY16 		= 16,
		KEY17 		= 17,
		KEY18 		= 18,
		KEY19 		= 19,
		YES			= 20,
		NO			= 21,
		ADDBIN      =22,
		DELBIN      =23,
		SAVEBIN      =24
	} VIEW_RESULT;


		void setHeaderTitle(std::string title);
		virtual VIEW_RESULT show();
		std::string getVarValue(std::string varName);

		int trxID;							// internal id / handle used for cancel

	protected:

		void setHtmlTemplate(std::string htmlTemplate);

		vfihtml::stringmap values;
		std::string htmlTemplate;
		std::string headerTitle;
		std::string allowedChars;

	private:
		virtual void prepareContent()=0;

};

}
#endif
