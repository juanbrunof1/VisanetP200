// related header --------------------------------------------------------------------------------------
#include "PrinterManager.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <html/prt.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
#include "Receipt.h"


using namespace core;

PrinterManager::PrinterManager() {
	this->displayError_CB = NULL;
	vfigui::uiSetPropertyString(vfigui::UI_PROP_PRINT_CSS,"prt.css");
}
PrinterManager::~PrinterManager() {}

/**
 *
 * @param cb
 * @param thisObject
 */
void PrinterManager::setDisplayError_CB(DisplayError_CB cb, void* thisObject) {
	this->displayError_CB = cb;
	this->displayError_CB_par1 = thisObject;
}

/**
 *
 * @return
 */
PrinterManager::PRN_RESULT PrinterManager::checkStatus() {
	int result;

	prtGetPropertyInt(vfiprt::PRT_PROP_STATE, &result);
	LOGF_TRACE("checkPrinterStatus = %d", result);

	if(result==vfiprt::PRT_OK) return SUCCESS;

	switch(result) {
		case vfiprt::PRT_PAPEREND:
			result = PAPER_END;
			break;
		case vfiprt::PRT_NO_PRINTER:
			result = NO_PRINTER;
			break;
		case vfiprt::PRT_BUSY:
			result = BUSY;
			break;
		default:
			result = FAILURE;
			break;
	}

	if(this->displayError_CB) this->displayError_CB(result, this->displayError_CB_par1);

	return (PRN_RESULT)result;
}


PrinterManager::PRN_RESULT PrinterManager::print(Receipt& receipt, bool printHeader, bool printBody, bool printFooter) {
	PRN_RESULT result;

	result = this->checkStatus();
	if(result!=SUCCESS) return result;

	if(printHeader && !receipt.getHeaderTemplateName().empty()) {
		vfiprt::prtURL(receipt.getValues(), receipt.getHeaderTemplateName());
		result = this->checkStatus();
		if(result!=SUCCESS) return result;
	}

	if(printBody && !receipt.getBodyTemplateName().empty()) {
		vfiprt::prtURL(receipt.getValues(), receipt.getBodyTemplateName());
		result = this->checkStatus();
		if(result!=SUCCESS) return result;
	}

	if(printFooter && !receipt.getFooterTemplateName().empty()) {
		vfiprt::prtURL(receipt.getValues(), receipt.getFooterTemplateName());
		result = this->checkStatus();
		if(result!=SUCCESS) return result;
	}

	return SUCCESS;
}

PrinterManager::PRN_RESULT PrinterManager::print(std::string rawHTML) {
	PRN_RESULT result;

	vfiprt::prtHTML(rawHTML);
	result = this->checkStatus();
	if(result!=SUCCESS) return result;

	return SUCCESS;
}


PrinterManager::PRN_RESULT PrinterManager::paperFeed() {
	vfiprt::prtHTML("<br style=\"page-break-after: always\">");
	return SUCCESS;
}

