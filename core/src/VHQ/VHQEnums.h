/*
 * VHQEnums.h
 *
 *  Created on: 6/9/2017
 *      Author: GabrielaT1
 */

#ifndef SRC_VHQ_VHQENUMS_H_
#define SRC_VHQ_VHQENUMS_H_
namespace core {
		typedef enum  	{	SUCCESS=0,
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
}

#endif /* SRC_VHQ_VHQENUMS_H_ */