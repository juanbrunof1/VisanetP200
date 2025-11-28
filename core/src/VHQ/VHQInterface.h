#ifndef CORE_VHQ_INTERFACE_H_INCLUDED
#define CORE_VHQ_INTERFACE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <vector>
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <agt/svc_tms.h>
#include "ipc/jsobject.h"
#include "VHQEnums.h"


// project headers -------------------------------------------------------------------------------------
using namespace vfiipc;

#define VHQ_ID_DEVICE "DeviceId"
#define VHQ_ID_STORE  "StoreId"
#define VHQ_ID_LANE   "LaneId"



namespace core {


class VHQIf 
{
	public:
		/*typedef enum  	{	SUCCESS=0,
							FAILURE=1,
							TIMEOUT=2,
							AGENT_NOT_RUNNING=99}  VHQ_RESULT;

		typedef enum  	{	BUSY=0,
							FREE=1,}    VHQ_APPSTATUS;

		typedef enum  	{	INSERT=0,
							UPDATE=1,}    VHQ_SQL_PARAMS;

		typedef enum  	{	TYPE_ID=0,
							TYPE_DEVICEPROF=1,
							TYPE_DIAGNOSTIC,
							TYPE_VERICENTRE}    VHQ_CUSTM_PRMTYPE;

		typedef enum  	{	REBOOT=0,
							RESTART=1,
							DLSTARTED,
							DLPERCENT,
							DLCOMPLETE,
							INSTALLDL,
							MAINTNCEEND,
							HEARTBEATRES,
							CONTACTSERVERSTART,
							CONTACTSERVEREND,
							CONTACTSERVERAPPROVAL,
							CONTENTUPDATES,
							CLOCKUPDATE,
							SERVERERRORS,
							INSTALLSTATUS,
							INSTALLPARAMS}    VHQ_EVT;

*/
		VHQIf ();

		
		VHQ_RESULT registerApp (std::string ApplicationName);
		VHQ_RESULT isAppRegister ( );
		VHQ_RESULT setAppStatus(VHQ_APPSTATUS AppStatus , bool inmediately);
		bool  getEvtStatus (VHQ_EVT Evt);
		bool  clearEvtStatus (VHQ_EVT Evt);
		std::string stFileNametoInstall ();
		std::string stPercentDownload ();
		VHQ_RESULT heartbeatResult();
		int serverError();
		VHQ_RESULT callServer(int secToWait);
		bool isServerConect(void);

		void setpathParamFiles (std::string path );
		void addParamFile (std::string filename );
		bool processParameters ();
		
		//Return PARAMS on JSON format	(TABLE)(REGISTER)(PARAMETER) = (VALUE)
		std::string getJSONParameters ();
		//DEFAULT  NamePrimaryKey="recID" for Corvet App
		std::vector<std::string> getSQLVHQParameters (	VHQ_SQL_PARAMS SQLTYPE , std::string NamePrimaryKey="recID");

		void addCustomParameter (std::string stParam , std::string value , VHQ_CUSTM_PRMTYPE TYPE);

	
	private:

		static int HandleApplicationEvent(struct tmsEventData* eventData , void* data);
		
		bool ValidateParamFile ( char *paramfilercv , char *paramfilepath );
		bool CopyFile (char * filesrc , char* filedest);
		int getParamFile ( );
		bool getSha1File (char *filepath , unsigned char *sha1);
		void createParamList(struct tmsAppInfo *appInfo, int param_mask);		
		unsigned long ulGetVhqEvt (VHQ_EVT inTypeEvt);
		bool  boGetVhqOtherEvt (VHQ_EVT inTypeEvt , bool clear=false);
		static const char* msgType_to_string(int msgType);
		static const char* status_to_string(int status);


		std::string     vhq_ApplicationName;
		VHQ_RESULT  			IsAppRegister;
		bool  			IsServerConect;
		VHQ_APPSTATUS     Application_Status;
		std::string 		FiletoInstall;
		std::string 		PercentDownload;
		VHQ_RESULT 		HeartbeatResult;
		int				ServerError;

		vfiipc::JSObject        JSObjparams;
		
		

		std::vector<struct tmsAppParameter> custom_parameters;
		std::vector<std::string> files_parameters;
		std::string pathParamFile;
		unsigned long EvtStatus;
		std::vector<VHQ_EVT> OtherEvtStatus;
		struct tmsEventData* appEvent;

};

}

#endif
