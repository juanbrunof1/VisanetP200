// related header --------------------------------------------------------------------------------------
#include "BaseView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------


using namespace core;
using namespace vfigui;

void BaseView::setHtmlTemplate(std::string htmlTemplate) {
	this->htmlTemplate = htmlTemplate;
}

void BaseView::setHeaderTitle(std::string title) {
	this->headerTitle = title;
}



BaseView::VIEW_RESULT BaseView::show() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	int res = uiInvokeURL(values, this->htmlTemplate);
	return (VIEW_RESULT)res;
/*
	switch(res) {
		case 0:
			return OK;
		case -1:
			return CANCEL;
		case -2:
			return TIMEOUT;
		default:
			// Views that return a selected item (positive values) must implement show()
			return ERROR;

	}
*/
}

std::string BaseView::getVarValue(std::string varName) {
	return this->values[varName];
}
