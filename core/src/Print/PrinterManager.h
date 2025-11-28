#ifndef CORE_PRINT_PRINTERMANAGER_H_INCLUDED
#define CORE_PRINT_PRINTERMANAGER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "Receipt.h"

typedef int (*DisplayError_CB)(int error, void* thisObject);


namespace core {
class PrinterManager {
	public:
		typedef enum  {SUCCESS=0, FAILURE, BUSY, PAPER_END, NO_PRINTER} PRN_RESULT;
		PrinterManager();
		virtual ~PrinterManager();

		void init();

		PRN_RESULT checkStatus();
		void setDisplayError_CB(DisplayError_CB cb, void* thisObject);

		PRN_RESULT print(Receipt& receipt, bool printHeader=true, bool printBody=true, bool printFooter=true);
		PRN_RESULT print(std::string rawHTML);
		PRN_RESULT paperFeed();

	private:
		DisplayError_CB displayError_CB;
		void* displayError_CB_par1;


};
};

#endif
