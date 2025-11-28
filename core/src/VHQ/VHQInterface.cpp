// related header --------------------------------------------------------------------------------------
#include "VHQInterface.h"
#include "parameters_parser.h"
#include "cfg_item.h"

// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <string>
#include <string.h>
#include <unistd.h>

#ifdef _VRXEVO
#include <svc_sec.h>
#else
#include <openssl/sha.h>
#endif


// other libs headers ----------------------------------------------------------------------------------
#include <agt/svc_tms.h>
#include <log/liblog.h>
#include <evt/libevt.h>

// project headers -------------------------------------------------------------------------------------
#include "../Application/Events.h"
#include "../Application/Error.h"
#include "../Utils/utils.h"
#include "../TinyXML/tinyxml.h"

using namespace core;

#define MAX_TRIES_REGISTER	10

#ifdef _VRXEVO
#define APP_PARM_DATA_FILE					"I:/AppParmFile.dat"
#else
#define APP_PARM_DATA_FILE					"/tmp/share/AppParmFile.dat"
#endif



VHQIf::VHQIf ()
{
	vhq_ApplicationName.clear();
	IsAppRegister = FAILURE;
	VHQIf::IsServerConect = false;
	Application_Status=FREE;
	custom_parameters.clear();
	files_parameters.clear();
	pathParamFile.clear();	
	JSObjparams.clear();
	EvtStatus = 0L;
	OtherEvtStatus.clear();
}

VHQ_RESULT VHQIf::registerApp (std::string ApplicationName)
{
	VHQ_RESULT RetVal=FAILURE;
	struct tmsReturn regRtn;
	//struct version TMS_app_ifc_ver;
	bool flagexit = false;
	short trycounter = MAX_TRIES_REGISTER;  //4 MAX  tries  

	LOGF_TRACE("-- **** VHQ **** --");
	LOGF_TRACE("-- registerApp --");
	LOGF_TRACE("-- AppName  [%s] --",ApplicationName.c_str());

	vhq_ApplicationName = ApplicationName;

	do
	{
		//regRtn = tms_registerApplication(vhq_ApplicationName.c_str(), 0xffffffff, (unsigned int)VHQIf::HandleApplicationEvent);
		regRtn = tms_registerApplication2(vhq_ApplicationName.c_str(),0xffffffff, VHQIf::HandleApplicationEvent ,(void*)this);
		trycounter--;

		LOGF_TRACE("-- status [%d] --",regRtn.status);

		switch (regRtn.status)
		{
			case TMS_STATUS_REQUESTED:
				RetVal = SUCCESS;
				flagexit = true;
			    LOGF_TRACE("svc_tms: Register App REQUESTED");
				/*TMS_app_ifc_ver = tms_getAgentVersion();

				if (errno != 0)
				{
					LOGF_TRACE("svc_tms_tester ERROR: tms_getAgentVersion() returned errno %d\n", errno));
				}
				else
				{
					LOGF_TRACE("svc_tms_tester: TMS Agent Version = %d.%d.%d-%s\n", TMS_app_ifc_ver.major, TMS_app_ifc_ver.minor, TMS_app_ifc_ver.maint, TMS_app_ifc_ver.build));
				}*/
				break;
			case TMS_STATUS_MSGQ_FAILURE:
			case TMS_STATUS_MSGSND_FAILURE:
			case TMS_STATUS_MSGRCV_FAILURE:
				LOGF_TRACE("svc_tms: MSGQ/MSGSND/MSGRCV ... FAIL");
				if(trycounter == 0)
				{
					LOGF_TRACE("svc_tms: AGENT_NOT_RUNNING");
					RetVal = AGENT_NOT_RUNNING;
					IsAppRegister = AGENT_NOT_RUNNING;
					/*-----------VHQ EVT-----------*/
					Event event;
					memset(&event, 0, sizeof(Event));
					event.id = evt_make_uid(1, EVT_VHQ);
					//memcpy(event.raised_data, &result, sizeof(int));
					evt_raise(&event);
					/*-----------------------------*/
					flagexit = true;
				}
				else
				{
					if(trycounter == MAX_TRIES_REGISTER - 1)
						sleep(8);
					else
						sleep(3);
				}
				break;
			case TMS_STATUS_AGENT_NOT_RUNNING:
				LOGF_TRACE("svc_tms: AGENT_NOT_RUNNING");
				RetVal = AGENT_NOT_RUNNING;
				IsAppRegister = AGENT_NOT_RUNNING;
				/*-----------VHQ EVT-----------*/
				Event event;
				memset(&event, 0, sizeof(Event));
				event.id = evt_make_uid(1, EVT_VHQ);
				//memcpy(event.raised_data, &result, sizeof(int));
				evt_raise(&event);
				/*-----------------------------*/
				flagexit = true;
				break;
			default:
				RetVal = FAILURE;
				break;
		}

		
	} while (!flagexit);

	LOGF_TRACE("-- inRet [%d] --",RetVal);
	
	return RetVal;
}

VHQ_RESULT VHQIf::isAppRegister ( )
{
	LOGF_TRACE("-- **** VHQ **** --");
	LOGF_TRACE("IsAppRegister [%d]",IsAppRegister);

	return IsAppRegister;
}

VHQ_RESULT VHQIf::setAppStatus(VHQ_APPSTATUS AppStatus , bool inmediately)
{	
	VHQ_RESULT ret_val = FAILURE;
	int result  = TMS_STATUS_SUCCESS;
	LOGF_TRACE(" -- vdVHQSetAppStatus -- ");
	LOGF_TRACE(" -- [%s] -- ",AppStatus == BUSY ? "*** BUSY ***":"*** FREE ***");
	
	Application_Status = AppStatus;

	if(inmediately)
	{
		if(Application_Status == BUSY)
		{

			LOGF_TRACE("%s: Calling tms_setApplicationState(%d, APP_STATUS_BUSY)\n", __FUNCTION__, appEvent->handle);
			
			result = tms_setApplicationState(appEvent->handle, APP_STATUS_BUSY);

			//SVC_WAIT(2 * 1000);
		}
		else
		{

			LOGF_TRACE("%s: Calling tms_setApplicationState(%d, APP_STATUS_FREE)\n", __FUNCTION__, appEvent->handle);

			result = tms_setApplicationState(appEvent->handle, APP_STATUS_FREE);
				
		}
		LOGF_TRACE("App Status tms [%d]",result);
	}

	if(result == TMS_STATUS_SUCCESS)
		ret_val = SUCCESS;
	
	return ret_val;
}

unsigned long VHQIf::ulGetVhqEvt (VHQ_EVT inTypeEvt)
{
	unsigned long locevt = 0L;
	
	switch (inTypeEvt)
	{
		case REBOOT:
			locevt = TMS_EVENT_NOTIFY_REBOOT_DEVICE;
			break;
		case RESTART:
			locevt = TMS_EVENT_NOTIFY_RESTART_APPS;
			break;
		case DLSTARTED:
			locevt = TMS_EVENT_NOTIFY_DOWNLOAD_STARTED;
			break;
		case DLPERCENT:
			locevt = TMS_EVENT_NOTIFY_DOWNLOAD_PERCENT;
			break;
		case DLCOMPLETE:
			locevt = TMS_EVENT_NOTIFY_DOWNLOAD_COMPLETE;
			break;
		case INSTALLDL:
			locevt = TMS_EVENT_NOTIFY_INSTALL_DOWNLOAD;
			break;
		case MAINTNCEEND:
			locevt = TMS_EVENT_NOTIFY_MAINTENANCE_END;
			break;
		case HEARTBEATRES:
			locevt = TMS_EVENT_NOTIFY_HEARTBEAT_RESULT;
			break;
		case CONTACTSERVERSTART:
			locevt = TMS_EVENT_NOTIFY_CONTACT_SERVER_START;
			break;
		case CONTACTSERVEREND:
			locevt = TMS_EVENT_NOTIFY_CONTACT_SERVER_END;
			break;
		case CONTACTSERVERAPPROVAL:
			locevt = TMS_EVENT_NOTIFY_CONTACT_SERVER_APPROVAL;
			break;
		case CONTENTUPDATES:
			locevt = TMS_EVENT_NOTIFY_CONTENT_UPDATES;
			break;
		case CLOCKUPDATE:
			locevt = TMS_EVENT_NOTIFY_CLOCK_UPDATE;
			break;
		case SERVERERRORS:
			locevt = TMS_EVENT_NOTIFY_SERVER_ERRORS;
			break;
		case INSTALLSTATUS:
			locevt = TMS_EVENT_NOTIFY_INSTALL_STATUS;
			break;
	}

	return locevt;
}

bool  VHQIf::boGetVhqOtherEvt (VHQ_EVT inTypeEvt , bool clear)
{
	std::vector<VHQ_EVT>::iterator it;
	bool boEvt = false;


	for(it = OtherEvtStatus.begin(); it!=OtherEvtStatus.end(); it++) 
	{
		if((*it) == inTypeEvt) 
		{
			boEvt=true;
			if(clear)
			{
				OtherEvtStatus.erase (it);
			}
			break;
		}
		
	}

	return boEvt;
}


bool  VHQIf::getEvtStatus (VHQ_EVT Evt)
{
	bool boVal=false;
	unsigned long locevt = 0L;
	
	//LOGF_TRACE(" -- getEvtStatus -- ");

	locevt = ulGetVhqEvt (Evt);
	
	//LOGF_TRACE("EvtStatus [%x] [%x] locevt",EvtStatus,locevt);

	if(EvtStatus & locevt )
	{
		boVal=true;
	}

	if(! boVal)	//4 Other Events
	{
		if( boGetVhqOtherEvt (Evt) )
			boVal=true;
	}

	//LOGF_TRACE(" boVal  [%d]",boVal);
	
	return boVal;
}

bool  VHQIf::clearEvtStatus (VHQ_EVT Evt)
{
	bool boVal=false;
	unsigned long locevt = 0L;
	//LOGF_TRACE(" -- clearEvtStatus -- ");
	//LOGF_TRACE(" Req Evt  [%d]",Evt);
	//LOGF_TRACE("EvtStatus [%x]",EvtStatus);

	locevt = ulGetVhqEvt (Evt);
	
	//LOGF_TRACE("EvtStatus [%x] [%x] locevt",EvtStatus,locevt);

	if(EvtStatus & locevt )
	{
		EvtStatus&=~locevt; //clear flag
		boVal=true;
	}

	if(! boVal)	//4 Other Events
	{
		if( boGetVhqOtherEvt (Evt , true) )
			boVal=true;
	}

	//LOGF_TRACE(" boVal  [%d]",boVal);
	
	return boVal;
}

std::string VHQIf::stFileNametoInstall ()
{
	LOGF_TRACE(" -- stFileNametoInstall [%s] -- ",FiletoInstall.c_str());
	return FiletoInstall;
}

std::string VHQIf::stPercentDownload ()
{
	LOGF_TRACE(" -- stPercentDownload [%s] -- ",PercentDownload.c_str());
	return PercentDownload;
}

VHQ_RESULT VHQIf:: heartbeatResult()
{
	LOGF_TRACE(" -- HeartbeatResult [%d] -- ",HeartbeatResult);
	return HeartbeatResult;
}

int VHQIf:: serverError()
{
	LOGF_TRACE(" -- serverError [%d] -- ",ServerError);
	return ServerError;
}




VHQ_RESULT VHQIf:: callServer(int secToWait)
{
	struct tmsReturn tms_ret;
	VHQ_RESULT RstVal = FAILURE;
	LOGF_TRACE("inVHQCallServer");
	
	LOGF_TRACE("svc_tms_tester: calling server");

	IsServerConect = false; // clear status
	
	tms_ret = tms_callServer(secToWait);
	
	if (tms_ret.status == TMS_STATUS_REQUESTED)
	{
		LOGF_TRACE("svc_tms_tester: server call requested\n");
		RstVal = SUCCESS;
	}
	else
	{
		LOGF_TRACE("svc_tms_tester: server call request FAILED (tms_ret.status = %d)!!!!");
	}
	
	return RstVal;
}

bool VHQIf:: isServerConect(void)
{
	LOGF_TRACE("-- inVHQServerOk --");
	LOGF_TRACE("-- IsServerConect  [%d] --",IsServerConect);
	return IsServerConect;
}



/**************************************************************************************************************/
/**************************************************************************************************************/
//3 ******************************************  Privates *********************************************************************************************
/**************************************************************************************************************/
/**************************************************************************************************************/
int VHQIf::HandleApplicationEvent( struct tmsEventData* eventData  ,  void* data)
{
	int param_count;
	int ret_val, result;
	char disp_str[256];
	char param_file_copy_name[MAX_TMS_FILENAME_LENGTH];
	char param_file_path_name[100]={0};
	struct tmsAppInfo appInfo;
	VHQIf* thisObject = (VHQIf*)data;
	bool boEvtNotify=false;
	

	LOGF_TRACE("-- HandleApplicationEvent --");

	thisObject->appEvent = eventData;


	memset(disp_str, 0, sizeof(disp_str));
	LOGF_TRACE("%s: Received App Message - %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
	sprintf(disp_str, "Received App Message - %s", VHQIf::msgType_to_string(thisObject->appEvent->evtType));

	LOGF_TRACE("%s: Got an application event\n\tStatus = %s", __FUNCTION__, VHQIf::status_to_string(thisObject->appEvent->status));
	LOGF_TRACE("\n\tType = %s", VHQIf::msgType_to_string(thisObject->appEvent->evtType));
	LOGF_TRACE("\n\tHandle = %d", thisObject->appEvent->handle);
	LOGF_TRACE("\n\tFilename = %s", thisObject->appEvent->filename);
	LOGF_TRACE("\n\tFileLocation = %s", thisObject->appEvent->filepath);
	LOGF_TRACE("\n\tEvent Mask = 0x%08x", thisObject->appEvent->eventMask);
	LOGF_TRACE("\n\tTransaction Type = %s\n", thisObject->appEvent->transactionType);



	switch (thisObject->appEvent->evtType)
	{
		case TMS_EVT_CALL_SERVER_RESPONSE:
			memset(disp_str, 0, sizeof(disp_str));
			if (thisObject->appEvent->status == TMS_STATUS_SUCCESS)
			{
			    
#ifdef VHQ_LIBIF_VRX		//REVD
				SVC_WAIT(2 * 1000);
#else
				sleep(2);
#endif
				LOGF_TRACE("Call Server Request Agt SUCCESSFUL");
				//thisObject->IsServerConect = true;  // TMS_EVT_CALL_SERVER_RESPONSE ----INDICATE THAT AGT RECEIVED THE REQUEST  not CONECT SUCCESS//Daee 19/05/2016
			}
			else
			{
				sprintf(disp_str, "Call Server Request Agt FAILED");
				//thisObject->IsServerConect = false;
			}

			LOGF_TRACE("%s: adding contact server button back\n", __FUNCTION__);
		break;

		case TMS_EVT_SET_APP_STATE:
			LOGF_TRACE("%s: Handling %s - eventMask = 0x%08x\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType), thisObject->appEvent->eventMask);
			/* Call service to set app state */

			if(thisObject->Application_Status == BUSY)
			{

				LOGF_TRACE("%s: Calling tms_setApplicationState(%d, APP_STATUS_BUSY)\n", __FUNCTION__, thisObject->appEvent->handle);
			
				ret_val = tms_setApplicationState(thisObject->appEvent->handle, APP_STATUS_BUSY);

				//SVC_WAIT(2 * 1000);
			}
			else
			{

				LOGF_TRACE("%s: Calling tms_setApplicationState(%d, APP_STATUS_FREE)\n", __FUNCTION__, thisObject->appEvent->handle);

				ret_val = tms_setApplicationState(thisObject->appEvent->handle, APP_STATUS_FREE);
				
			}
			memset(disp_str, 0, sizeof(disp_str));
			sprintf(disp_str, "tms_setApplicationState() returned %s", VHQIf::status_to_string(ret_val)); 

		break;

		case TMS_EVT_GET_TMS_CONFIG_RESPONSE:
			memset(disp_str, 0, sizeof(disp_str));
			if (thisObject->appEvent->status == TMS_STATUS_SUCCESS)
			{
#ifdef VHQ_LIBIF_VRX		//REVD
				SVC_WAIT(2 * 1000);
#else
				sleep(2);
#endif
				sprintf(disp_str, "Get Config Location SUCCESSFUL");


				if (strlen(thisObject->appEvent->filename))
				{
					sprintf(disp_str, "Config file located at %s", thisObject->appEvent->filename);
				}
				else
				{
					sprintf(disp_str, "No Config File Location Returned");
				}

			}
			else
			{
				sprintf(disp_str, "Get Config Location FAILED");
			}

			LOGF_TRACE("%s: adding get config button back\n", __FUNCTION__);
		break;

		case TMS_EVT_SET_TMS_CONFIG_RESPONSE:
			
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			/* Call service to set app state */

			sprintf(disp_str, "Config Update returned %s", VHQIf::status_to_string(thisObject->appEvent->status));

			LOGF_TRACE("%s: adding set config button back\n", __FUNCTION__);
		break;

		case TMS_EVT_SET_APP_INFO:
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			/* Call service to set app state */

			memset(&appInfo, 0, sizeof(struct tmsAppInfo));

			thisObject->createParamList(&appInfo, thisObject->appEvent->eventMask);

			LOGF_TRACE("%s: Calling tms_setApplicationInfo(%d) - appInfo.parameterCount = %d, appInfo.parameterList = 0x%08x\n", __FUNCTION__, thisObject->appEvent->handle,

			appInfo.parameterCount, appInfo.parameterList);
			
			for (param_count = 0; param_count < appInfo.parameterCount; param_count++)
			{
				LOGF_TRACE("\tParameter %d: name = %s, value = %s, type = %d\n", param_count, appInfo.parameterList[param_count].parameterName,
				appInfo.parameterList[param_count].parameterValue, appInfo.parameterList[param_count].parameterType);
			}

			ret_val = tms_setApplicationInfo(thisObject->appEvent->handle, appInfo);

			if(appInfo.parameterList)
				free(appInfo.parameterList);

			memset(disp_str, 0, sizeof(disp_str));
			
			sprintf(disp_str, "tms_setApplicationInfo() returned %s",VHQIf::status_to_string(ret_val));
			
			LOGF_TRACE("%s: tms_setApplicationInfo() returned %s (%d)", __FUNCTION__, VHQIf::status_to_string(ret_val), ret_val); 

		break;

		case TMS_EVT_SET_PARM_LIST:

			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			/* Call service to set parameter list */

			param_count = thisObject->getParamFile ();

			LOGF_TRACE("%s: Calling tms_setApplicationParameterList(%d, %d, %s)\n", __FUNCTION__, thisObject->appEvent->handle,param_count, APP_PARM_DATA_FILE);
			
			ret_val = tms_setApplicationParameterList(thisObject->appEvent->handle, param_count , APP_PARM_DATA_FILE);

			memset(disp_str, 0, sizeof(disp_str));
			sprintf(disp_str, "tms_setApplicationParameterList() returned %s",  VHQIf::status_to_string(ret_val));
			
		break;

		case TMS_EVT_GET_FILE:

			
			// TODO: PENDING IMPLEMENTATION GET FILE
			
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			memset(param_file_copy_name, 0, sizeof(param_file_copy_name));
			/* Make sure filename is valid */
			/*
			if (strcmp(appEvent->filename, "test.ini") == 0)
			{
				int copy_result;
				int chmod_ret, chown_ret;
				char groupname[16];
				struct group *psGroup;
				struct passwd *psPasswd;

				sprintf(param_file_copy_name, "I:/test.ini");
				LOGF_TRACE("%s: Copying %s to %s\n", __FUNCTION__, appEvent->filename, param_file_copy_name);
				copy_result = CopyFile("test.ini", param_file_copy_name);
				LOGF_TRACE("%s: Copy result = %d\n", __FUNCTION__, copy_result);

				if (copy_result == 0)
					result = TMS_STATUS_SUCCESS;
				else
				{
					sprintf(disp_str, "Error %d copying test.ini to %s", copy_result, param_file_copy_name);
					result = TMS_STATUS_ERROR;
				}
			}
			else
			{
				sprintf(disp_str, "Invalid Parameter File to Get-%s", appEvent->filename);
				LOGF_TRACE("%s: Invalid parameter filename - %s\n", __FUNCTION__, appEvent->filename);
				result = TMS_STATUS_FILENAME_ERROR;
			}


			LOGF_TRACE("%s: Calling tms_getApplicationFileAvailable(%d, %s, %s, TRUE)\n", __FUNCTION__, appEvent->handle, status_to_string(result), param_file_copy_name);
			ret_val = tms_getApplicationFileAvailable(appEvent->handle, result, param_file_copy_name, TRUE);

			memset(disp_str, 0, sizeof(disp_str));
			sprintf(disp_str, "tms_getApplicationFileAvailable() returned %s", status_to_string(ret_val));
			*/

		break;

		case TMS_EVT_PUT_FILE:

					
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			// TODO: WILL BE CHECK FOR PUT FILE TYPES!!!
			LOGF_TRACE("\n\tPUT FILE TYPE = %d", thisObject->appEvent->putFileType);
			memset(param_file_copy_name, 0, sizeof(param_file_copy_name));
			strcpy(param_file_copy_name, thisObject->appEvent->filename);

			/* Make sure filename is valid */
			//3 JUST PARAMETER FILES
			if (thisObject->ValidateParamFile (param_file_copy_name , param_file_path_name))
			{
				bool boCopy;
				result = TMS_STATUS_ERROR;

				boCopy = thisObject->CopyFile(param_file_copy_name , param_file_path_name);
				
				LOGF_TRACE("%s: Copy result = %d\n", __FUNCTION__, boCopy);

				if (boCopy)
				{
					if(thisObject->processParameters ())
					{
						LOGF_TRACE("Parameters process OK!!!!!");
						result = TMS_STATUS_SUCCESS;
						thisObject->getJSONParameters(); //REVD
						boEvtNotify=true;
						thisObject->OtherEvtStatus.push_back (INSTALLPARAMS); //1 set other Event
					}
				}
				else
				{
					sprintf(disp_str, "Error %d copying %s to %s", boCopy, param_file_copy_name,param_file_path_name);
				}

				LOGF_TRACE("%s: Calling tms_setFileOperationResult(%d, %s, TMS_EVT_PUT_FILE)\n", __FUNCTION__, thisObject->appEvent->handle, VHQIf::status_to_string(result));

				ret_val = tms_setFileOperationResultWithDescription(thisObject->appEvent->handle, result, TMS_EVT_PUT_FILE, NULL);

				memset(disp_str, 0, sizeof(disp_str));
				if (result == TMS_STATUS_SUCCESS)
					sprintf(disp_str, "tms_setFileOperationResult() returned %s",  VHQIf::status_to_string(ret_val));
			}
			else
			{
				result = TMS_STATUS_ERROR;
			}
			
		break;

		case TMS_EVT_DEL_FILE:
			
			// TODO: PENDING IMPLEMENTATION PUT FILE

			LOGF_TRACE("%s: Handling %s - Delete Filename = %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType), thisObject->appEvent->filename);
			/* Call service and just respond with a SUCCESS message */
            /*
			LOGF_TRACE("%s: Calling tms_setFileOperationResult(%d, TMS_STATUS_ERROR, TMS_EVT_DEL_FILE) - svc_tms_tester does not delete files\n", __FUNCTION__, appEvent->handle);

			ret_val = tms_setFileOperationResultWithDescription(appEvent->handle, TMS_STATUS_ERROR, TMS_EVT_DEL_FILE, "App DEL not supported");

			memset(disp_str, 0, sizeof(disp_str));
			sprintf(disp_str, "tms_setFileOperationResult() returned %s", status_to_string(ret_val)); */
		break;

		case TMS_EVT_NOTIFICATION:
			
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));

			/* Just display a message with the notification event */
			memset(disp_str, 0, sizeof(disp_str));
			
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_REBOOT_DEVICE)
			{
				strcat(disp_str, "Device Rebooting ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_REBOOT_DEVICE;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_RESTART_APPS)
			{
				struct tmsReturn tms_ret;
				strcat(disp_str, "Restarting Apps ");

				LOGF_TRACE("Un-Registering App %s\n",thisObject->vhq_ApplicationName.c_str());
				tms_ret = tms_unregisterApplication(thisObject->vhq_ApplicationName.c_str());
				if (tms_ret.status == TMS_STATUS_REQUESTED)
					LOGF_TRACE("svc_tms_tester: Un-Register requested\n");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_RESTART_APPS;
				/*-----------------------------*/


			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_DOWNLOAD_STARTED)
			{
				strcat(disp_str, "Download Started-file=");
				strcat(disp_str, thisObject->appEvent->filename);
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_DOWNLOAD_STARTED;
				thisObject->FiletoInstall.clear();
				thisObject->PercentDownload.clear();
				thisObject->FiletoInstall=thisObject->appEvent->filename;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_DOWNLOAD_PERCENT)
			{
				char percent_str[16];

				memset(percent_str, 0, sizeof(percent_str));
				sprintf(percent_str, "%d", thisObject->appEvent->notificationData.downloadPercent);

				strcat(disp_str, "Download Percent Update-file=");
				strcat(disp_str, thisObject->appEvent->filename);
				strcat(disp_str, "at ");
				strcat(disp_str, percent_str);
				strcat(disp_str, " percent ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_DOWNLOAD_PERCENT;
				thisObject->PercentDownload=percent_str;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_DOWNLOAD_COMPLETE)
			{
				strcat(disp_str, "Download Complete-file=");
				strcat(disp_str, thisObject->appEvent->filename);
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_DOWNLOAD_COMPLETE;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_INSTALL_DOWNLOAD)
			{
				strcat(disp_str, "Installing downloaded file - ");
				strcat(disp_str, thisObject->appEvent->filename);
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_INSTALL_DOWNLOAD;
				thisObject->FiletoInstall.clear();
				thisObject->FiletoInstall=thisObject->appEvent->filename;
				thisObject->setAppStatus(BUSY,true); //2 FOR SECURE
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_MAINTENANCE_END)
			{
				strcat(disp_str, "Maintenance Completed");
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_MAINTENANCE_END;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_HEARTBEAT_RESULT)
			{
				strcat(disp_str, "Heartbeat Completed - ");
				if (thisObject->appEvent->status == TMS_STATUS_SUCCESS)
				{
					strcat(disp_str, "SUCCESSFUL");
					thisObject->HeartbeatResult = SUCCESS;
				}
				else
				{
					strcat(disp_str, "FAILURE");
					thisObject->HeartbeatResult = FAILURE;
				}
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_HEARTBEAT_RESULT;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_CONTACT_SERVER_START)
			{
				strcat(disp_str, "Contacting Server");
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_CONTACT_SERVER_START;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_CONTACT_SERVER_END)
			{
				strcat(disp_str, "Server Contact Complete");
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_CONTACT_SERVER_END;
				thisObject->IsServerConect = true;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_CONTACT_SERVER_APPROVAL)
			{
				/* Should never get this notification.  It is a duplicate of CONTACT_SERVER_START, but when registering
				for this notifcation, it means the app wants to approve server contact */
				strcat(disp_str, "Contact Server Approval");
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_CONTACT_SERVER_APPROVAL;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_CONTENT_UPDATES)
			{
				strcat(disp_str, "Content Update");
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_CONTENT_UPDATES;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_CLOCK_UPDATE)
			{
				strcat(disp_str, "Clock Updated ");
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_CLOCK_UPDATE;
				/*-----------------------------*/
			}
			if (thisObject->appEvent->eventMask & TMS_EVENT_NOTIFY_SERVER_ERRORS)
			{
				char temp_str[128];

				LOGF_TRACE("%s: Server Error Notification - Error = %s (%d)\n", __FUNCTION__, thisObject->appEvent->filename, thisObject->appEvent->status);
				sprintf(temp_str, "Server Error %d", thisObject->appEvent->status);
				thisObject->ServerError=thisObject->appEvent->status;
				strcat(disp_str, temp_str);
				strcat(disp_str, " ");
				/*-----------------------------*/
				thisObject->EvtStatus|=TMS_EVENT_NOTIFY_SERVER_ERRORS;
				/*-----------------------------*/
			}

			boEvtNotify=true;
			
		break;

		case TMS_EVT_DO_TRANSACTION:
			
			// TODO: PENDING IMPLEMENTATION DO TXN
			
			LOGF_TRACE("%s: Handling %s - transaction = %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType), thisObject->appEvent->transactionType);
			/* Call service and just respond with a SUCCESS message */
			/*
			LOGF_TRACE("%s: Calling tms_setTransactionResult(%d, TMS_STATUS_SUCCESS)\n", __FUNCTION__, appEvent->handle);
		
			ret_val = tms_setTransactionResult(appEvent->handle, TMS_STATUS_SUCCESS);

			memset(disp_str, 0, sizeof(disp_str));
			sprintf(disp_str, "tms_setTransactionResult() returned %s", status_to_string(ret_val)); */

		break;

		case TMS_EVT_REGISTER_APP_RESPONSE:
			
			memset(disp_str, 0, sizeof(disp_str));
			if (thisObject->appEvent->status == TMS_STATUS_SUCCESS)
			{
				sprintf(disp_str, "Registration SUCCESSFUL");
				thisObject->IsAppRegister = SUCCESS;
				//tms_setApplicationState(-1, APP_STATUS_BUSY);
			}
			else
			{
				sprintf(disp_str, "Registration FAILED");
				thisObject->IsAppRegister = FAILURE;

			}
		
		break;

		case TMS_EVT_UNREGISTER_APP_RESPONSE:
			memset(disp_str, 0, sizeof(disp_str));
			if (thisObject->appEvent->status == TMS_STATUS_SUCCESS)
			{
				sprintf(disp_str, "Un-Registration SUCCESSFUL");
			}
			else
			{
				sprintf(disp_str, "Un-Registration FAILED");
			}
	
		case TMS_EVT_GET_SERVER_INSTANCE:
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			/* Call service to set app state */

			if (thisObject->appEvent->status == TMS_STATUS_SUCCESS)
			{
				sprintf(disp_str, "GetServerInstance returned %s SUCCESSFULLY", thisObject->appEvent->filename);
			}
			else
				sprintf(disp_str, "GetServerInstance returned ERROR %s", VHQIf::status_to_string(thisObject->appEvent->status));

		break;

		case TMS_EVT_LOCK_SERVER_INSTANCE:
			
			// TODO: PENDING IMPLEMENTATION SERVER INSTANCE
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			/* Call service to set app state */
			/*
			if (appEvent->status == TMS_STATUS_SUCCESS)
			{
				if (backup_requested)
				{
					backup_requested = FALSE;
					backup_active = TRUE;
					strcpy(prevInstance1, appEvent->filename);
					sprintf(disp_str, "LockServerInstance 'backup' SUCCESSFUL - Old Instance = %s", prevInstance1);
					LOGF_TRACE("LockServerInstance 'backup' SUCCESSFUL - Old Instance = %s\n", prevInstance1);
				}
				else
				{
					third_active = TRUE;
					strcpy(prevInstance2, appEvent->filename);
					sprintf(disp_str, "LockServerInstance 'third' SUCCESSFUL - Old Instance = %s", prevInstance2);
					LOGF_TRACE("LockServerInstance 'third' SUCCESSFUL - Old Instance = %s\n", prevInstance2);
				}


			}
			else
			{
				sprintf(disp_str, "LockServerInstance returned ERROR %s", status_to_string(appEvent->status));
				LOGF_TRACE("LockServerInstance returned ERROR %s\n", status_to_string(appEvent->status));
			}*/

		break;


		case TMS_EVT_RELEASE_SERVER_INSTANCE:
			
			// TODO: PENDING IMPLEMENTATION RELEASE SERVER INSTANCE
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			/* Call service to set app state */
			/*
			if (appEvent->status == TMS_STATUS_SUCCESS)
			{
				if (backup_active)
				{
					backup_active = FALSE;
					sprintf(disp_str, "ReleaseServerInstance 'backup' SUCCESSFUL");
					LOGF_TRACE("ReleaseServerInstance 'backup' SUCCESSFUL - %s restored\n", prevInstance1);
				}
				else if (third_active)
				{
					third_active = FALSE;
					sprintf(disp_str, "ReleaseServerInstance 'third' SUCCESSFUL");
					LOGF_TRACE("ReleaseServerInstance 'third' SUCCESSFUL - %s restored\n", prevInstance2);
				}
			}
			else
			{
				sprintf(disp_str, "ReleaseServerInstance returned ERROR %s", status_to_string(appEvent->status));
				LOGF_TRACE("ReleaseServerInstance returned ERROR %s\n", status_to_string(appEvent->status));
			}*/

		break;

		case TMS_EVT_APP_ALERT_RESULT:
			LOGF_TRACE("%s: Handling %s\n", __FUNCTION__, VHQIf::msgType_to_string(thisObject->appEvent->evtType));
			/* Call service to set app state */

			if (thisObject->appEvent->status == TMS_STATUS_SUCCESS)
			{
				sprintf(disp_str, "App Alert sent SUCCESSFULLY");
			}
			else
				sprintf(disp_str, "App Alert ERROR %s", VHQIf::status_to_string(thisObject->appEvent->status));

		break;
	}


	if(boEvtNotify)
	{
		/*-----------------------------*/
		/*-----------------------------*/
		/*-----------------------------*/
		/*-----------VHQ EVT-----------*/
		Event event;
		memset(&event, 0, sizeof(Event));
		event.id = evt_make_uid(1, EVT_VHQ);
		//memcpy(event.raised_data, &result, sizeof(int));
		evt_raise(&event);
		/*-----------------------------*/
		/*-----------------------------*/
		/*-----------------------------*/
	}

	LOGF_TRACE("Evt [%s]",disp_str);
	
	LOGF_TRACE("%s: returning from handler\n", __FUNCTION__);

	return 0;
}

void VHQIf::setpathParamFiles (std::string path )
{
	LOGF_TRACE(" -- setpathParamFiles -- ");
	LOGF_TRACE(" -- path[%s] -- ",path.c_str());
	pathParamFile = path;
}


void VHQIf::addParamFile (std::string filename )
{
	LOGF_TRACE(" -- addParamFile -- ");
	LOGF_TRACE(" -- filename[%s] -- ",filename.c_str());
	files_parameters.push_back (filename);
}

bool VHQIf::ValidateParamFile ( char *paramfilercv , char *paramfilepath )
{
	bool isvalid=false;
	std::string filefromsrv = paramfilercv;
	
	LOGF_TRACE(" -- ValidateParamFile -- ");

	LOGF_TRACE(" -- ValidateParamFile[%s] -- ",paramfilercv); 
	
	for (std::vector<std::string>::iterator it = files_parameters.begin() ; it != files_parameters.end(); ++it)
	{
  		if (filefromsrv.find( (*it) )!= std::string::npos)
		{
			LOGF_TRACE(" -- VALID!!!! -- ");
			sprintf (paramfilepath,"%s/%s",pathParamFile.c_str() , (*it).c_str());
			LOGF_TRACE(" path:%s  ",paramfilepath);
			isvalid=true;
			break;
		}
	}
	
	return isvalid;
}

bool VHQIf::CopyFile (char * filesrc , char* filedest)
{
    char buf[BUFSIZ];
    size_t size;
	FILE* source;
	FILE* dest;

    source = fopen(filesrc, "rb");
    dest = fopen(filedest, "wb");

	LOGF_TRACE(" -- CopyFile  [%s] --> [%s] -- ",filesrc,filedest);

	if(source == NULL || dest == NULL)
	{
		LOGF_TRACE(" -- fail open files -- ");
		return false;
	}

	size = fread(buf, 1, BUFSIZ, source);
    while (size)
	{
        fwrite(buf, 1, size, dest);
        size = fread(buf, 1, BUFSIZ, source);
    }

    fclose(source);
    fclose(dest);

	return true;
}

bool VHQIf::processParameters ()
{
	bool boRet = false;
	char paramfilepath[40]={0};
	char temp[10]={0};
	std::list<cfg_item> list_items;
	parameters_parser *parser;

	LOGF_TRACE(" -- processParameters -- ");
	JSObjparams.clear();

	for (std::vector<std::string>::iterator it = files_parameters.begin() ; it != files_parameters.end(); ++it)
	{
		sprintf (paramfilepath,"%s/%s",pathParamFile.c_str() , (*it).c_str());
		LOGF_TRACE(" -- file (%s) -- ",paramfilepath);

		parser = new parameters_parser(paramfilepath);
			
		if (!parser->processData()) 
		{
			LOGF_TRACE("Parsing VHQ data failed!!!!!!!!!!");
		} 
		else 
		{
			LOGF_TRACE("Parsing OK.");
			boRet = true;
		}
		
		list_items = parser->GetData().ToList();

		for (std::list<cfg_item>::iterator item=list_items.begin(); item != list_items.end(); ++item)
		{
			LOGF_TRACE("Container: %s, index: %d, field: %s, value: %s\n", (*item).Container.c_str(), (*item).Index, (*item).FieldName.c_str(), (*item).Value.c_str());
			sprintf (temp , "%d" , (*item).Index);
			JSObjparams((*item).Container.c_str())(temp)((*item).FieldName.c_str())=((*item).Value.c_str());
		}	

		delete(parser);
		list_items.clear();
	}
	return boRet;
}

//Return PARAMS on JSON format	(TABLE)(REGISTER)(PARAMETER) = (VALUE)
std::string  VHQIf::getJSONParameters ()
{
	std::string strParameters = JSObjparams.dump();
	LOGAPI_HEXDUMP_RAW_TRACE(strParameters.c_str(), strParameters.length());
	return strParameters;
}

std::vector<std::string> VHQIf::getSQLVHQParameters (	VHQ_SQL_PARAMS SQLTYPE , std::string NamePrimaryKey)
{
	std::vector<std::string> Querys;
	std::string Flds;
	std::string Values;

	LOGF_TRACE(" -- getSQLVHQParameters -- ");
	
	Querys.clear();
	Flds.clear();
	Values.clear();

	if(SQLTYPE == INSERT || SQLTYPE == UPDATE)
	{
		for (vfiipc::JSObject::iterator it = JSObjparams.begin() ;it!= JSObjparams.end() ; ++it)
		{
			LOGF_TRACE(" -- Table [%s] -- ",it->first.c_str());

			for (vfiipc::JSObject::iterator it2 = it->second.begin() ;it2!= it->second.end() ; ++it2)
			{
				for (vfiipc::JSObject::iterator it3 = it2->second.begin() ;it3!= it2->second.end() ; ++it3)
				{
					LOGF_TRACE(" -- Register [%s] Field [%s] Value(%s)-- ",it2->first.c_str(),it3->first.c_str(), it3->second.getString().c_str());

					switch (SQLTYPE)
					{
						case INSERT: 
							if(it3 != it2->second.begin()) {Flds += ","; Values += ",";} 
							Flds += it3->first; 
							Values += "'" + it3->second.getString() + "'";
							break;
						case UPDATE: 
							if(it3 != it2->second.begin()) {Flds += ",";} 
							Flds += it3->first + "=" + "'" + it3->second.getString() + "'"; 
							break;
					}
					
				}

				switch (SQLTYPE)
				{
					case INSERT: Querys.push_back ("INSERT INTO " + it->first + " ( " + Flds + ")" + " VALUES( " + Values + ");" ); break;
					case UPDATE: Querys.push_back ("UPDATE " + it->first + " SET  " + Flds + "  WHERE  (" + NamePrimaryKey + "=" +  it2->first + ");" ); break;
				}

				Flds.clear();
				Values.clear();
				
				LOGAPI_HEXDUMP_RAW_TRACE(Querys.back().c_str(), Querys.back().length());
				
			}
		}
	}

	return Querys;
}



int VHQIf::getParamFile ( )
{
	int inCount=0;
	FILE * pFile;
	unsigned char sha1[20 + 1]={0};
	char filepath[60 + 1]={0};
	char temp[50 + 1]={0};
	char buff[300 + 1]={0};
	
	LOGF_TRACE(" -- getParamFile -- ");

	pFile = fopen ( APP_PARM_DATA_FILE , "wb" );
	
	if (pFile==NULL) 
	{
		LOGF_TRACE ("File error"); 
		return inCount;
	}

	LOGF_TRACE(" -- pathParamFile[%s] -- ",pathParamFile.c_str()); 
	
	for (std::vector<std::string>::iterator it = files_parameters.begin() ; it != files_parameters.end(); ++it)
	{
		LOGF_TRACE(" -- filename[%s] -- ",(*it).c_str()); 
		sprintf (filepath,"%s/%s",pathParamFile.c_str(),(*it).c_str());
		LOGF_TRACE(" -- path filename[%s] -- ",filepath); 

		if(getSha1File( filepath, sha1))
		{
			for(int i=0; i<20; i++)
			{
				sprintf(&temp[strlen(temp)], "%02X", sha1[i]);
			}
			sprintf (buff,"%s  SHA-1  %s \n" , (*it).c_str() , temp);
			LOGF_TRACE("list [%s]",buff);
			fwrite (buff , sizeof(char), sizeof(buff), pFile);
			inCount++;
		}	
		memset (sha1,0,sizeof sha1);
		memset (filepath,0,sizeof filepath);
		memset (temp,0,sizeof temp);
		memset (buff,0,sizeof buff);
	}

	LOGF_TRACE(" -- getParamFile : inCount=%d-- ",inCount);
	fclose (pFile);
	return inCount;
}

bool VHQIf::getSha1File (char *filepath , unsigned char *sha1)
{
	FILE * pFile;
	long lSize;
	char * buffer;
	size_t result;

	LOGF_TRACE(" -- getSha1File -- ");

	pFile = fopen (filepath , "rb" );
	
	if (pFile==NULL) 
	{
		LOGF_TRACE ("File error"); 
		return false;
	}

		// obtain file size:
	fseek (pFile , 0 , SEEK_END);
#ifndef _VRXEVO
	lSize = ftello (pFile);
#else
	lSize = ftell (pFile);
#endif
	rewind (pFile);

	LOGF_TRACE(" -- lSize=%ld -- ",lSize);

	if(lSize == -1)
	{
		LOGF_TRACE ("Read Error");
		return false;
	}
	

	// allocate memory to contain the whole file:
	buffer = (char*) malloc (sizeof(char)*lSize);
	if (buffer == NULL) 
	{
		LOGF_TRACE ("Memory error"); 
		return false;
	}

	// copy the file into the buffer:
	result = fread (buffer,1,lSize,pFile);
	if (result != lSize) 
	{
		LOGF_TRACE ("Reading error");
		return false;
	}

	/* the whole file is now loaded in the memory buffer. */

	// terminate
	fclose (pFile);

	//Do what ever with buffer
	unsigned char obuf[20 + 1] = {0};

	//#if 0
	#ifdef _VRXEVO
	SHA1(NULL,(unsigned char*)buffer, strlen((const char*)buffer), obuf);
	#else
	SHA1((const unsigned char*)buffer, strlen((const char*)buffer), obuf);
	#endif
	//#endif

	//ACR_SHA( (unsigned char *) buffer,strlen((const char*)buffer),obuf,ACROPT_SHA1);

	LOGF_TRACE ("sha1");
	LOGAPI_HEXDUMP_RAW_TRACE(obuf, 20);

	free(buffer);

	memcpy(sha1 , obuf , 20);

	LOGF_TRACE ("sha1 out");
	LOGAPI_HEXDUMP_RAW_TRACE(sha1, 20);

	return true;
}

void VHQIf::addCustomParameter (std::string stParam , std::string value , VHQ_CUSTM_PRMTYPE TYPE)
{
	struct tmsAppParameter param;

	LOGF_TRACE(" -- addCustomParameter -- ");
	
	LOGF_TRACE(" -- stParam [%s] value[%s] type [%d]-- ",stParam.c_str(),value.c_str(),TYPE);

	if (stParam.empty () || value.empty () )
		return;

	if (TYPE != TYPE_ID && TYPE != TYPE_DEVICEPROF && TYPE != TYPE_DIAGNOSTIC && TYPE != TYPE_VERICENTRE )
		return;

	memset (&param , 0 ,sizeof param);

	memcpy (param.parameterName , stParam.c_str(), sizeof param.parameterName);
	
	memcpy (param.parameterValue, value.c_str(), sizeof param.parameterValue);

	switch (TYPE)
	{
		case TYPE_ID:
			param.parameterType = TMS_PARAMETER_TYPE_IDENTIFIER;
			break;
		case TYPE_DEVICEPROF:
			param.parameterType = TMS_PARAMETER_TYPE_DEVICE_PROFILE;
			break;
		case TYPE_DIAGNOSTIC:
			param.parameterType = TMS_PARAMETER_TYPE_DIAGNOSTIC;
			break;
#ifndef _VRXEVO
		case TYPE_VERICENTRE:
			param.parameterType = TMS_PARAMETER_TYPE_VERICENTER;
			break;
#endif
	}

	custom_parameters.push_back (param);
	LOGF_TRACE(" -- addCustomParameter ... ok!!!-- ");
	return;
}

void VHQIf::createParamList(struct tmsAppInfo *appInfo, int param_mask)
{
	int i, entry_index;
	int num_params = 0;
	struct tmsAppParameter* parameter_array = NULL;

	
	LOGF_TRACE(" -- createParamList -- ");


	/* Find out how many parameters to send */

	
	for (i = 0; i < custom_parameters.size() ; i++)
	{
		if (custom_parameters[i].parameterType & param_mask)
		{
			num_params++;
			LOGF_TRACE("%s: custom_parameter[%d] (type = %d) matches mask 0x%08x - num_params incremented to %d\n", __FUNCTION__, i, custom_parameters[i].parameterType, param_mask, num_params);
		}
	}


	if(num_params > 0)
	{
		LOGF_TRACE("%s: Allocating %d bytes for %d parameters\n", __FUNCTION__, num_params * sizeof(struct tmsAppParameter), num_params);
		parameter_array = (struct tmsAppParameter*)malloc(num_params * sizeof(struct tmsAppParameter));
		
		if (parameter_array)
		{
			memset(parameter_array, 0, (num_params * sizeof(struct tmsAppParameter)));
			for (i = 0, entry_index = 0; i <  custom_parameters.size() && (entry_index < num_params); i++)
			{
				if (custom_parameters[i].parameterType & param_mask)
				{
					LOGF_TRACE("%s: custom_parameter[%d] (type = %d) matches mask 0x%08x - adding to index %d\n", __FUNCTION__, i, custom_parameters[i].parameterType, param_mask, entry_index);
					memcpy (parameter_array[entry_index].parameterName , custom_parameters[i].parameterName, sizeof custom_parameters[i].parameterName);
					memcpy (parameter_array[entry_index].parameterValue , custom_parameters[i].parameterValue, sizeof custom_parameters[i].parameterValue);
					parameter_array[entry_index].parameterType =  custom_parameters[i].parameterType;
					entry_index++;
				}
			}
			appInfo->parameterCount = num_params;
		}
		else
			appInfo->parameterCount = 0;


		appInfo->parameterList = parameter_array;
	}
	else
		appInfo->parameterCount = 0;

}

const char* VHQIf::msgType_to_string(int msgType)
{
	std::string logmsg;
	logmsg.clear();
	
	switch (msgType)
	{
		case TMS_EVT_CALL_SERVER_RESPONSE:
			logmsg = "Call Server";
			break;
		case TMS_EVT_SET_APP_STATE:
			logmsg = "Get APP State";
			break;
		case TMS_EVT_GET_TMS_CONFIG_RESPONSE:
			logmsg = "Get TMS Config";
			break;
		case TMS_EVT_SET_TMS_CONFIG_RESPONSE:
			logmsg = "Set TMS Config";
			break;
		case TMS_EVT_SET_APP_INFO:
			logmsg = "Get APP Info";
			break;
		case TMS_EVT_SET_PARM_LIST:
			logmsg = "Get Parameter List";
			break;
		case TMS_EVT_GET_FILE:
			logmsg = "Get File";
			break;
		case TMS_EVT_PUT_FILE:
			logmsg = "Put File";
			break;
		case TMS_EVT_DEL_FILE:
			logmsg = "Delete File";
			break;
		case TMS_EVT_NOTIFICATION:
			logmsg = "Event Notfication";
			break;
		case TMS_EVT_DO_TRANSACTION:
			logmsg = "Do Transaction";
			break;
		case TMS_EVT_REGISTER_APP_RESPONSE:
			logmsg = "Register";
			break;
		case TMS_EVT_UNREGISTER_APP_RESPONSE:
			logmsg = "Un-Register";
			break;
		case TMS_EVT_GET_SERVER_INSTANCE:
			logmsg = "Get Srv Inst";
			break;
		case TMS_EVT_LOCK_SERVER_INSTANCE:
			logmsg = "Lock Srv Inst";
			break;
		case TMS_EVT_RELEASE_SERVER_INSTANCE:
			logmsg = "Release Srv Inst";
			break;
		case TMS_EVT_APP_ALERT_RESULT:
			logmsg = "App Event Result";
			break;
		default:
			logmsg = "Unknown";
			break;
	}

	return logmsg.c_str();

}

const char* VHQIf::status_to_string(int status)
{
	std::string logmsg;
	logmsg.clear();
	
	switch (status)
	{
	case TMS_STATUS_SUCCESS:
		logmsg = "Success";
		break;
	case TMS_STATUS_ERROR:
		logmsg = "Error";
		break;
	case TMS_STATUS_UNSUPPORTED_FEATURE:
		logmsg = "Unsupported Feature";
		break;
	case TMS_STATUS_CONTENT_AVAILABLE:
		logmsg = "Content Avaliable";
		break;
	case TMS_STATUS_NO_CONSUMER:
		logmsg = "No Consumer";
		break;
	case TMS_STATUS_FILENAME_ERROR:
		logmsg = "Filename ERROR";
		break;
	case TMS_STATUS_CONTENT_FAILURE:
		logmsg = "Status Content Failure";
		break;
	case TMS_STATUS_MSGQ_FAILURE:
		logmsg = "Message Queue FAILURE";
		break;
	case TMS_STATUS_MSGSND_FAILURE:
		logmsg = "Message Send FAILURE";
		break;
	case TMS_STATUS_MSGRCV_FAILURE:
		logmsg = "Message Receive FAILURE";
		break;
	case TMS_STATUS_APP_EVENT_AVAIL:
		logmsg = "App Event Available";
		break;
	case TMS_STATUS_REQUESTED:
		logmsg = "Requested";
		break;
	case TMS_STATUS_REGISTER_FAIL:
		logmsg = "Register Fail";
		break;
	case TMS_STATUS_REGISTER_NAME_TOO_LONG:
		logmsg = "Register Name Too Long";
		break;
	case TMS_STATUS_EINVAL:
		logmsg = "Error in Value";
		break;
	case TMS_STATUS_AGENT_NOT_RUNNING:
		logmsg = "Agent Not Running";
		break;
	case TMS_STATUS_SERVER_INSTANCE_ERROR:
		logmsg = "Srv Inst Error";
		break;
	case TMS_STATUS_SERVER_INSTANCE_LOCK_ERROR:
		logmsg = "Srv Inst Lock Error";
		break;
	case TMS_STATUS_SERVER_INSTANCE_LOCK_TIMEOUT_ERROR:
		logmsg = "Srv Inst Lock Timeout Error";
		break;
	case TMS_STATUS_SERVER_INSTANCE_ALREADY_LOCKED:
		logmsg = "Srv Inst Already Locked";
		break;
	case TMS_STATUS_SERVER_INSTANCE_MAX_LOCK_REQ_EXCEEDED:
		logmsg = "Too Many SrvInst Lock Requests";
		break;
	case TMS_STATUS_SERVER_INSTANCE_UNLOCK_ERROR:
		logmsg = "Srv Inst Unlock Error";
		break;
	case TMS_STATUS_SERVER_INSTANCE_CONFIG_LOAD_ERROR:
		logmsg = "Srv Inst Config Load Error";
		break;
	case TMS_STATUS_AGENT_BUSY_ERROR:
		logmsg = "Agent Busy Error";
		break;
	default:
		logmsg = "Unknown";
		break;
	}
	
	return logmsg.c_str();
}





