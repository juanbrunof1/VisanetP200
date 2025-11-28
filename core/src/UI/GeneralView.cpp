// related header --------------------------------------------------------------------------------------
#include "GeneralView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

GeneralView::GeneralView(std::string html_template) 
{
	this->setHtmlTemplate(html_template);
}

void GeneralView::setValueContent (std::string key , std::string value) 
{
	LOGF_TRACE("GeneralView::setValueContent");
	LOGF_TRACE("key[%s]=value[%s]",key.c_str(),value.c_str());
	values[key] = value;	
}

void GeneralView::prepareContent() 
{
	LOGF_TRACE("GeneralView::prepareContent");
	LOGF_TRACE("html_template = %s",htmlTemplate.c_str());
	LOGF_TRACE("values size = %d",values.size());
}


GeneralView::VIEW_RESULT GeneralView::show( )
{
	return BaseView::show();
}
