#ifndef CORE_CPP_MANAGER_H_INCLUDED
#define CORE_CPP_MANAGER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <com/libcom.h>
#include <com/libccp.h> 
// project headers -------------------------------------------------------------------------------------



namespace core {

class CCPManager {
	public:

		typedef enum  	{	SUCCESS=0,
							FAILURE=1,
							TIMEOUT=2}  CPP_RESULT;

		typedef enum	{	MAIN_MENU=0	,
							CONFIG_MENU	,
							DIAG_MENU	,							
							INFO_MENU		}	CCP_SELECT;
		
		CCPManager();
		virtual ~CCPManager();

		//default path info in case that user not set
	    CPP_RESULT CCP_SHOW( CCP_SELECT which , std::string path_infodb="flash/info.db") ;

	private:

	};

}

#endif
