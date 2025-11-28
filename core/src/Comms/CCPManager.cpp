// related header --------------------------------------------------------------------------------------
#include "CCPManager.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <errno.h>
#include <stdio.h>
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <com/libcom.h>
#include <log/liblog.h>
#include <com/libccp.h> 
// project headers -------------------------------------------------------------------------------------
#include "../Application/Error.h"


using namespace core;



CCPManager::CCPManager() 
{
	LOGF_INFO("Start CCPManager");
}

CCPManager::~CCPManager() 
{
	LOGF_INFO("End CCPManager");
}

CCPManager::CPP_RESULT CCPManager::CCP_SHOW( CCP_SELECT which ,std::string path_infodb) 
{
	CCPMenuName menu=CCP_MENU_MAIN;
	
	LOGF_INFO("CCP_SHOW  db[%s]",path_infodb.c_str());

	
	switch (which)
	{
		case MAIN_MENU:
			 menu = CCP_MENU_MAIN_NO_PWD;
			 break;
		case CONFIG_MENU:
			 menu = CCP_MENU_CONFIGURATION_NO_PWD;
			 break;
		case DIAG_MENU:
			 menu = CCP_MENU_DIAGNOSTIC;
			 break;
		case INFO_MENU:
			 menu = CCP_MENU_INFORMATION;
			 break;
		default:
			 return FAILURE;
	}

	 if( ccp_show(menu, path_infodb.c_str(), false) == CCP_LIB_OK)
	 {
	 	LOGF_INFO("No error occurred while calling CCP_SHOW MENU");
		return SUCCESS;
	 }
	 else
	 {
		LOGF_INFO("FAILURE ON CALLING CCP_SHOW MENU");
		return FAILURE;
	 }
	
}



