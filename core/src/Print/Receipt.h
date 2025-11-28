#ifndef CORE_PRINT_RECEIPT_H_INCLUDED
#define CORE_PRINT_RECEIPT_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
// project headers -------------------------------------------------------------------------------------

namespace core {
class Receipt {
	public:
		void setHeaderTemplateName(std::string headerTemplateName);
		void setBodyTemplateName(std::string bodyTemplateName);
		void setFooterTemplateName(std::string footerTemplateName);

		std::string getHeaderTemplateName();
		std::string getBodyTemplateName();
		std::string getFooterTemplateName();

		std::string getVarValue(std::string varName);
		void setVarValue(std::string varName, std::string varValue);
		vfihtml::stringmap getValues();


	private:
		std::string headerTemplateName;
		std::string bodyTemplateName;
		std::string footerTemplateName;

		vfihtml::stringmap values;



};
};

#endif
