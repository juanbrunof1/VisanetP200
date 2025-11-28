// related header --------------------------------------------------------------------------------------
#include "CommWrapper.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <cstddef>
#include <errno.h>
#include <sstream>
#include <stdio.h>
#include <string>
#include <string.h>
#ifdef _VRXEVO
#include <ssl2/SVC_NET.H>
#endif
// other libs headers ----------------------------------------------------------------------------------
#include <com/libcom.h>
#include <ipc/jsobject.h>
#include <log/liblog.h>
#include <unistd.h>  //pgc 22May21

// project headers -------------------------------------------------------------------------------------
#include "../Application/Error.h"

int waitForData(com_ConnectHandle *handle, int writeable, unsigned int timeout);

using namespace core;

#ifndef _VRXEVO
typedef void (*comCallbackConnectionType) (enum com_ConnectionEvent event, enum com_ConnectionType type, const void *data, void *priv, enum com_ErrorCodes com_errno);
#endif


int CommWrapper::inTypeNetwork = 0;
int CommWrapper::inNwEvent = 0;
int CommWrapper::gcom_errno = 0;



void myCallback(enum com_ConnectionEvent event, enum com_ConnectionType type, const void *data, void *priv, enum com_ErrorCodes com_errno) {
	LOGF_TRACE("CONN EVT = %d", event);
	int err;
	if(event==COM_EVENT_SSL_CONFIRM_POLICY_OVERRIDE) {
		 LOGF_TRACE("COMM SETPASS ERR = %d (%d)", com_SetPassword(COM_PASSWORD_SSL_POLICY_ACCEPT,data, "POLICY_ACCEPTED_INSECURE_NONPCICOMPLIANT_DANGEROUS", (com_ErrorCodes*)&err), err);
	}
}

CommWrapper::CommWrapper() {
	this->networkHandle = NULL;
	this->connectionHandle = NULL;
	//this->inTypeNetwork = 0;
	//this->inNwEvent = 0;

}

CommWrapper::~CommWrapper() {

}

/**
 *
 * @return
 */
core::CommWrapper::COMM_RESULT CommWrapper::init() {
	int result = FAILURE;

	//JRS ADD AGAIN
	//remove(NETWORK_PROFILE_FILENAME);
	//this->currentMedia = UNDEF;

	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	while(1)
	{
		sleep(1);
		remove(NETWORK_PROFILE_FILENAME);
		this->currentMedia = UNDEF;

		result = com_Init(NULL);
		if(result==0)
		{
			LOGF_TRACE("JE- com_Init = OK");
			break;
		}
		else
		{
			LOGF_TRACE("JE- com_Init = %d", result);
			continue;
		}
	}
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5

	//while (com_Init(NULL) == -1) {
    //    LOGF_TRACE( "Could not init com, probably comdaemon not yet up, try again");
    //    //sleep(1);
    //}


	this->connTOUT = 10000;
	this->respTOUT = 30000;
	this->tcpHeader4 = false;
	this->tcpNoHeader = false;
	NetworkSetCallback();
	return SUCCESS;
}

//JRS 25/01/2017
void CommWrapper::NetworkSetCallback( void )
{
	enum com_ErrorCodes com_errno;

	com_NetworkSetCallback(CommWrapper::comNetworkStatus,(void*)this,&com_errno);
}

void CommWrapper::comNetworkStatus (com_NetworkEvent event, com_NetworkType type, const void *data, void *priv,  com_ErrorCodes com_errno)
{

	CommWrapper *thisObj  = (CommWrapper*) data;
	LOGF_TRACE("com_NetworkEvent = %d",(int) event);
	LOGF_TRACE("com_NetworkType = %d",(int) type);
	LOGF_TRACE("com_ErrorCodes = %d",(int) com_errno);
	thisObj->inTypeNetwork =(int)type;
	thisObj->inNwEvent =(int)event;
	thisObj->gcom_errno = (int)com_errno;

	LOGF_TRACE("thisObj->inTypeNetwork = %d",(int) thisObj->inTypeNetwork);
	LOGF_TRACE("thisObj->inNwEvent = %d",(int) thisObj->inNwEvent);

	LOGF_TRACE("thisObj->inTypeNetwork = %d",(int) thisObj->getNetworkType());
	
	
}

int CommWrapper::getNetworkType( void )
{
	LOGF_TRACE("getNetworkType = %d",(int) inTypeNetwork);
	return inTypeNetwork;
}


int CommWrapper::getNetworkEvent( void )
{
	LOGF_TRACE("getNetworkEvent = %d",(int) inTypeNetwork);
	return inNwEvent;
}

int CommWrapper::getErrorCode( void )
{
	LOGF_TRACE("com_ErrorCodes = %d", (int)gcom_errno);
	return gcom_errno;
}

void CommWrapper::setConnTOUT(unsigned long connTOUT) {
	this->connTOUT = connTOUT;
}

void CommWrapper::setRespTOUT(unsigned long respTOUT) {
	this->respTOUT = respTOUT;
}

void CommWrapper::setTcpHeader4(bool use4) {
	this->tcpHeader4 = use4;
}

void CommWrapper::setTcpNoHeader(bool noHrd) {
	this->tcpNoHeader = noHrd;
}



/**
 *
 * @param ip
 * @param port
 * @param tout
 * @param protocol
 * @param caCertFile
 * @param protVersion
 * @param cipherList
 * @param policy
 * @return
 */
core::CommWrapper::COMM_RESULT CommWrapper::connect(	std::string ip,
															unsigned short port,
															std::string protocol,
															std::string caCertFile,
															std::string protVersion,
															std::string cipherList,
															int policy,
															std::string phoneNumber,
															bool useDialBackup,
															std::string mdmDialMode,
															std::string  mdmDialType,
															std::string mdmModulation,
															std::string  mdmFastConnect,
															std::string  mdmBlindDial,
															std::string mdmErrorCorrection,
															std::string mdmDataCompression,
															bool sync
															) {

	enum com_ErrorCodes com_errno;
	Error::setCode("");

	if((useDialBackup || this->currentMedia==DIALUP) && !phoneNumber.size()) {
		Error::setCode("core_missing_host_address");
		LOGF_TRACE("PHONE = %s", phoneNumber.c_str());
		return FAILURE;
	}
	if((!ip.size() || !port) && this->currentMedia!=DIALUP) {
		Error::setCode("core_missing_host_address");
		LOGF_TRACE("IP = %s", ip.c_str());
		return FAILURE;
	}



	this->createConnectionProfile (	ip,
									port,
									this->connTOUT,
									protocol,
									caCertFile,
									protVersion,
									cipherList,
									policy,
									phoneNumber,
									useDialBackup,
									mdmDialMode,
									mdmDialType,
									mdmModulation,
									mdmFastConnect,
									mdmBlindDial,
									mdmErrorCorrection,
									mdmDataCompression);

	if (sync){
		this->isAsync = false;
		this->connectionHandle = com_Connect(CONNECTION_PROFILE_FILENAME, myCallback, NULL, this->connTOUT, &com_errno);
	}
	else{
		this->isAsync = true;
		this->connectionHandle = com_ConnectAsync(CONNECTION_PROFILE_FILENAME, NULL, NULL, &com_errno);

	}

	this->gcom_errno = (int)com_errno;

	if(!this->connectionHandle) {
    	return FAILURE;
    }

    return SUCCESS;
}

/**
 *
 * @return
 */
core::CommWrapper::COMM_RESULT CommWrapper::disconnect() {
	if(this->connectionHandle) {
		com_ConnectClose(this->connectionHandle, NULL);
		this->connectionHandle = NULL;
	}
	return SUCCESS;
}

/**
 *
 * @param data
 * @param len
 * @return
 * @note Adds a 2 bytes header with the len of the message
 */
core::CommWrapper::COMM_RESULT CommWrapper::send(const void *data, size_t len) {
	int result;
	COMM_RESULT commResult=SUCCESS;
	size_t alreadySent=0;
	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	unsigned int selectError;
	char *buffer;
	char temp[4];

	if(!this->connectionHandle) return FAILURE;
	if(!len) return FAILURE;


	if(this->currentMedia!=DIALUP) {

		if(!this->tcpNoHeader)
		{
			if(this->tcpHeader4)
				buffer = new char[len+4];
			else
				buffer = new char[len+2];

			if(!buffer) return FAILURE;

			if(this->tcpHeader4) {
				temp[0] = (len & 0xFF000000) >> 24;
				temp[1] = (len & 0x00FF0000) >> 16;
				temp[2] = (len & 0x0000FF00) >> 8;
				temp[3] = (len & 0x000000FF);
				memcpy(buffer, temp, 4);
				memcpy(&buffer[4], (char*)data, len);
				len+=4;

			}
			else {
				temp[0] = (len & 0x0000FF00) >> 8;
				temp[1] = (len & 0x000000FF);
				memcpy(buffer, temp, 2);
				memcpy(&buffer[2], (char*)data, len);
				len+=2;

			}
		}
		else
		{ 
			buffer = new char[len];
			memcpy(buffer, (char*)data, len);
		}
	}
	else {
		buffer = new char[len];
		memcpy(buffer, (char*)data, len);
	}

	LOGF_TRACE("SENDING...");
	LOGAPI_HEXDUMP_RAW_TRACE(buffer, len);

    while(alreadySent != len) {
        result = com_Send(this->connectionHandle, buffer + alreadySent, len - alreadySent, &com_errno);
        LOGF_TRACE("SEND RESULT = %d  %d", result, com_errno);
		this->gcom_errno = (int)com_errno;
        if(result==-1) {
        	if(this->isCritical(com_errno)) {
        		// TODO: set global error
        		//Error::description = "xx";
        		//ErrorX::set("bbb", 1);
        		commResult=FAILURE;
        		break;
        	}
            /*Output buffer is full, so wait until writeable*/
            if(com_Select(this->connectionHandle, COM_SELECT_WRITE, 10000, &selectError, 0) != 1) {
        		// TODO: set global error
            	commResult=FAILURE;
        		break;
            }
            continue;  // writeable again
        }
        alreadySent += result;
    }

    delete[] buffer;
    return commResult;

}

/**
 *
 * @param data
 * @param tout
 * @return
 * @note assumes a 2 bytes header with the length of the message
 */
core::CommWrapper::COMM_RESULT CommWrapper::receive(void *data, size_t maxLen, size_t *bytesRead) {



	if(!this->connectionHandle) return FAILURE;


	if(this->currentMedia!=DIALUP) {
		return this->receiveTCP(data, maxLen, bytesRead);
	} else {
		return this->receiveModem(data, maxLen, bytesRead);
	}


}

core::CommWrapper::COMM_RESULT CommWrapper::waitAsync() {

	enum com_ErrorCodes com_errno;

	if(com_ConnectWait(this->connectionHandle, 10000, &com_errno) == COM_CONNECTION_STATUS_CONNECT){
		this->gcom_errno = com_errno;
		return SUCCESS;
	} else {
		this->gcom_errno = com_errno;
		return FAILURE;
	}


}

core::CommWrapper::COMM_RESULT CommWrapper::receiveTCP(void *data, size_t maxLen, size_t *bytesRead) {
	unsigned int flags;
	int result=0;
	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	char *buffer = (char *)data;
	size_t alreadyRead=0;
	size_t reportedLen=0;
	char temp[4];

	*bytesRead = 0;

	if(!this->connectionHandle) return FAILURE;

	
	// Read X bytes No Header 			 --------------------------------------------------------------
	if(this->tcpNoHeader)
	{
		LOGF_TRACE("tcpNoHeader...");

		while(1)
		{
			
			result = com_Select(this->connectionHandle, COM_SELECT_READ, this->respTOUT, &flags, &com_errno);

			LOGF_TRACE("tcpNoHeader_com_Select...[%d]",result);
			this->gcom_errno = (int)com_errno;

			switch(result) {
				case -1:
					// TODO: set global error
					return FAILURE;
				case 0:
					return TIMEOUT;
				default:
					break;
			}

			LOGF_TRACE("tcpNoHeader...");

			result = com_Receive(this->connectionHandle, buffer + alreadyRead, maxLen, &com_errno);
			this->gcom_errno = (int)com_errno;

			LOGF_TRACE("tcpNoHeader_com_Receive...[%d]",result);



			switch(result) {
				case -1:
					if(this->isCritical(com_errno)) {
						// TODO: set global error
						return FAILURE;
					}
					else {
						continue;
					}
				case 0:
					// remote socket closed
					return FAILURE;
				default:
					break;

			}
			
			
			alreadyRead += result;
			LOGF_TRACE("alreadyRead...[%d]",alreadyRead);
			//return SUCCESS;
			//if(alreadyRead>=maxLen)
			{
				*bytesRead=alreadyRead;

				LOGF_TRACE("RECV LOG HEX...");
				LOGAPI_HEXDUMP_RAW_TRACE(buffer, alreadyRead);

				return SUCCESS;
			}

		}
	}
	else
	{
			// Read X bytes header to get length --------------------------------------------------------------

		while(1) {
			result = com_Select(this->connectionHandle, COM_SELECT_READ, this->respTOUT, &flags, &com_errno);
			this->gcom_errno = (int)com_errno;
			switch(result) {
				case -1:
					// TODO: set global error
					return FAILURE;
				case 0:
					return TIMEOUT;
				default:
					break;
			}


			if(this->tcpHeader4)
				result = com_Receive(this->connectionHandle, temp, 4, &com_errno);
			else
				result = com_Receive(this->connectionHandle, temp, 2, &com_errno);

			this->gcom_errno = (int)com_errno;

			switch(result) {
				case -1:
					if(this->isCritical(com_errno)) {
						// TODO: set global error
						return FAILURE;
					}
					else {
						continue;
					}
				case 0:
					// remote socket closed
					return FAILURE;
				default:
					break;

			}

			if(this->tcpHeader4) {
				reportedLen = temp[3];
				reportedLen|= (temp[2] << 8);
				reportedLen|= (temp[1] << 16);
				reportedLen|= (temp[0] << 24);
			}
			else {
				reportedLen = temp[1];
				reportedLen|= (temp[0] << 8);
			}

			break;
		}

		if(reportedLen>maxLen) reportedLen=maxLen;

		LOGF_TRACE("REPORTED LEN = %d", reportedLen);

		// Read the body ----------------------------------------------------------------------------------

		while(1) {
			LOGF_TRACE("WHILE RECEIVE");
			
			switch(com_Select(this->connectionHandle, COM_SELECT_READ, this->respTOUT, &flags, &com_errno)) {
				case -1:
					// TODO: set global error
					LOGF_TRACE ("ERROR ERRNO (%d)",com_errno);
					this->gcom_errno = (int)com_errno;
					return FAILURE;
				case 0:
					LOGF_TRACE ("TIMEOUT ERRNO (%d)",com_errno);
					this->gcom_errno = (int)com_errno;
					return TIMEOUT;
				default:
					LOGF_TRACE ("default ERRNO (%d)",com_errno);
					this->gcom_errno = (int)com_errno;
					break;
			}
			

			result = com_Receive(this->connectionHandle, buffer + alreadyRead, reportedLen - alreadyRead, &com_errno);
			LOGF_TRACE("result=%d",result);
			this->gcom_errno = (int)com_errno;
			switch(result) {
				case -1:
					if(this->isCritical(com_errno)) 
					{
						// TODO: set global error
						LOGF_TRACE ("ERROR ERRNO (%d)",com_errno);
						return FAILURE;
					}
					else
					{
						continue;
					}
				case 0:
					// remote socket closed
					LOGF_TRACE ("ERROR ERRNO (%d)",com_errno);
					return FAILURE;
				default:
					LOGF_TRACE ("default ERRNO (%d)",com_errno);
					break;

			}
			alreadyRead += result;
			if(alreadyRead>=reportedLen)
			{
				*bytesRead=alreadyRead;

				LOGF_TRACE("RECV...");
				LOGAPI_HEXDUMP_RAW_TRACE(buffer, alreadyRead);

				return SUCCESS;
			}
		}
		
	}
}



core::CommWrapper::COMM_RESULT CommWrapper::receiveModem(void *data, size_t maxLen, size_t *bytesRead) {
	int result;
	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	char *buffer = (char *)data;

	*bytesRead = 0;

	if(!this->connectionHandle) return FAILURE;
	result = waitForData(this->connectionHandle, 0, this->respTOUT);
	switch(result) {
		case -1:
			return FAILURE;
		case 0:
			return TIMEOUT;
	}

	result = com_Receive(this->connectionHandle, buffer, maxLen, &com_errno);
	if(result<0) return FAILURE;

	*bytesRead = result;
	return SUCCESS;
}

bool CommWrapper::isCritical(enum com_ErrorCodes com_errno) {

	if(!this->connectionHandle) return true;

    enum com_ConnectionType type = com_GetConnectionType(this->connectionHandle, NULL);

    if(type == COM_CONNECTION_TYPE_SSL) {
        if (com_errno == COM_ERR_CON_SSL_BUSY) {
            return false;
        }
        return true;
    }

    if (com_errno == (COM_SYSTEM_ERRNO_BASE+EAGAIN) || com_errno == (COM_SYSTEM_ERRNO_BASE+EWOULDBLOCK)) {
        return false;
    }

    return true;

}


/**
 *
 * @return
 */
int CommWrapper::getBSDSocket() {
	if(!this->connectionHandle) return -1; //return NULL;
	return(com_ConnectGetFD(this->connectionHandle, NULL));
}

void CommWrapper::createConnectionProfile(	std::string ip,
											unsigned short port,
											unsigned long tout,
											std::string protocol,
											std::string caCertFile,
											std::string protVersion,
											std::string cipherList,
											int policy,
											std::string phoneNumber,
											bool useDialBackup,
											std::string mdmDialMode,
											std::string  mdmDialType,
											std::string mdmModulation,
											std::string  mdmFastConnect,
											std::string  mdmBlindDial,
											std::string mdmErrorCorrection,
											std::string mdmDataCompression)	{

	FILE* hConnProfileFile;

	std::stringstream buffer;

	buffer << "<CONNECTION_PROFILE>";

	if(this->currentMedia==ETHE || this->currentMedia==WIFI) {
		buffer << "<CONNECTION>															\
							<TYPE>" << protocol << "</TYPE>								\
							<NETWORK>" << NETWORK_PROFILE_FILENAME << "</NETWORK>		\
							<ADDRESS>" << ip << "</ADDRESS>								\
							<PORT>" << port << "</PORT>									\
							<TIMEOUT>" << tout << "</TIMEOUT>							\
							<MUTUAL>0</MUTUAL>											\
							<SSL_CA_CERT_FILE>" << caCertFile << "</SSL_CA_CERT_FILE>	\
							<SSL_PROT_VERSION>" << protVersion << "</SSL_PROT_VERSION>	\
							<SSL_CIPHER_LIST>" << cipherList << "</SSL_CIPHER_LIST>		\
							<SSL_POLICY>" << policy <<"</SSL_POLICY>					\
						</CONNECTION>";
	}
	if(this->currentMedia==GPRS) {
				buffer << "<NAME>GPRS_CONNECTION</NAME>												\
							<CONNECTION>													\
							<TYPE>"<< protocol <<"</TYPE>								\
							<NETWORK>" << NETWORK_PROFILE_FILENAME << "</NETWORK>		\
							<ADDRESS>"<< ip <<"</ADDRESS>								\
							<PORT>"<< port <<"</PORT>									\
							<TIMEOUT>"<< tout <<"</TIMEOUT>							\
							<SSL_CA_CERT_FILE>" << caCertFile << "</SSL_CA_CERT_FILE>	\
							<SSL_PROT_VERSION>"<< protVersion <<"</SSL_PROT_VERSION>	\
							<SSL_CIPHER_LIST>"<< cipherList <<"</SSL_CIPHER_LIST>		\
							<SSL_POLICY>"<< policy <<"</SSL_POLICY>					\
						</CONNECTION>";
	}

	if(useDialBackup || this->currentMedia==DIALUP) {
		buffer << "<CONNECTION>																\
						<TYPE>" << "RAW_MODEM" << "</TYPE>									\
						<DEVICE_NAME>" << "MDM_INT" << "</DEVICE_NAME>						\
						<ADDRESS>" << phoneNumber << "</ADDRESS>							\
						<TIMEOUT>" << tout << "</TIMEOUT>									\
						<DIAL_MODE>" << mdmDialMode << "</DIAL_MODE>						\
						<DIAL_TYPE>" << mdmDialType << "</DIAL_TYPE>						\
						<MODULATION>" << mdmModulation << "</MODULATION>					\
						<BLIND_DIALING>" << mdmBlindDial << "</BLIND_DIALING>				\
						<ERROR_CORRECTION>" << mdmErrorCorrection << "</ERROR_CORRECTION>	\
						<DATA_COMPRESSION>" << mdmDataCompression << "</DATA_COMPRESSION>	\
						<FAST_CONNECT>" << mdmFastConnect << "</FAST_CONNECT>				\
					</CONNECTION>";
	}


	buffer << "</CONNECTION_PROFILE>";


	LOGF_TRACE("PROFILE = %s", buffer.str().c_str());

	hConnProfileFile = fopen(CONNECTION_PROFILE_FILENAME, "w");

	if(!hConnProfileFile) {
		LOGF_TRACE("ERROR CREANDO ARCHIVO");
		return;
	}

	fputs(buffer.str().c_str(), hConnProfileFile);
	fclose(hConnProfileFile);
}



bool CommWrapper::isMediaSupported(COMM_MEDIA media) {
	int supportedInterfaces=0;
	enum com_ErrorCodes com_errno;

	if(com_GetDevicePropertyInt(COM_PROP_SUPP_INTERFACES, &supportedInterfaces, &com_errno)!=0) return false;

	switch(media) {
		case ETHE:
			if(supportedInterfaces & COM_LAN_1) return true;
			break;
		case DIALUP:
			if(supportedInterfaces & COM_MODEM) return true;
			break;
		case SERIAL1:
			if(supportedInterfaces & COM_SERIAL_1) return true;
			break;
		case SERIAL2:
			if(supportedInterfaces & COM_SERIAL_2) return true;
			break;
		case WIFI:
			if(supportedInterfaces & COM_WIFI) return true;
			break;
		case GPRS:
			if(supportedInterfaces & COM_GPRS) return true;
			break;
		case BT:
			if(supportedInterfaces & COM_BLUETOOTH) return true;
			break;
	}

	return false;

}


CommWrapper::COMM_RESULT CommWrapper::applyNetworkSettings(	std::string media,
										std::string name,
										bool autoStart,
										unsigned long tout,
										int dhcpEnabled,
										std::string localIP,
										std::string netmask,
										std::string gateway,
										std::string dns1,
										std::string dns2,
										std::string gprsAuth,
										std::string gprsAPN,
										std::string gprsUser,
										std::string gprsPWD,
										std::string gprsPIN,
										std::string wifissid,
										std::string wifikey_mgmt,
										std::string wifipsk,
										bool preConfig) {
	FILE* hNetworkProfile;
	std::string type="";
	std::string deviceName="";
	std::string startMode;
	std::stringstream buffer;
	enum com_ErrorCodes errNo;


	if(autoStart) startMode = "AUTO";
	else startMode = "ON-DEMAND";

	if(media=="ethe") {
		type = "LAN";
		deviceName = "ETH0";
		this->currentMedia = ETHE;
	}
	else if(media=="dialsync") {
		this->currentMedia = DIALUP;
		return SUCCESS;
	}
	else if(media=="GPRS") {
		deviceName = "GPRS0";
		this->currentMedia = GPRS;
		com_SetDevicePropertyInt(COM_PROP_POWER_MANAGEMENT_MODE, COM_GPRS_URC_RSSI | COM_GPRS_URC_PACKET_SWITCH | COM_ALL_NETWORK_STATUS_ON,  &errNo );
		LOGF_TRACE("ERROR POWERING GPRS [errno %d]", (int)errNo);


		if(com_SetDevicePropertyString(COM_PROP_GSM_SIM_PIN, gprsPIN.c_str(), &errNo))
		{
			LOGF_TRACE("PIN could not be set [errno %d]", (int)errNo);
		}
	}else if(media=="WLAN") {
		deviceName = "WLAN0";
		this->currentMedia = WIFI;
	}

	else {
		return FAILURE;
	}

	if(preConfig)
	{
		if(this->currentMedia==ETHE) {
			buffer << "<NETWORK_PROFILE>               \
				          <TYPE>PRECONFIGURED</TYPE>   \
				          <TIMEOUT>40000</TIMEOUT>     \
				          <DEVICE_NAME>ETH0</DEVICE_NAME> \
				          </NETWORK_PROFILE>";
		}

		if(this->currentMedia==GPRS) {
				buffer << "<NETWORK_PROFILE>           \
				          <TYPE>PRECONFIGURED</TYPE>   \
				          <TIMEOUT>60000</TIMEOUT>     \
				          <DEVICE_NAME>GPRS0</DEVICE_NAME> \
				          </NETWORK_PROFILE>";
		}

		if(this->currentMedia==WIFI) {
				buffer << "<NETWORK_PROFILE>           \
				          <TYPE>PRECONFIGURED</TYPE>   \
				          <TIMEOUT>40000</TIMEOUT>     \
				          <DEVICE_NAME>WLAN0</DEVICE_NAME> \
				          </NETWORK_PROFILE>";
		}
	}
	else {
		if(this->currentMedia==ETHE) {
			buffer << "<NETWORK_PROFILE>										\
						<TYPE>" << type << "</TYPE>								\
						<DEVICE_NAME>" << deviceName << "</DEVICE_NAME>			\
						<STARTUP_MODE>" << startMode << "</STARTUP_MODE>		\
						<TIMEOUT>" << tout << "</TIMEOUT>						\
						<DHCP_ENABLED>" << dhcpEnabled << "</DHCP_ENABLED>		\
						<IP_ADDRESS>" << localIP << "</IP_ADDRESS>				\
						<NETMASK>" << netmask << "</NETMASK>					\
						<GATEWAY>" << gateway << "</GATEWAY>					\
						<DNS_1>" << dns1 << "</DNS_1>							\
						<DNS_2>" << dns2 << "</DNS_2>							\
					</NETWORK_PROFILE>";
		}

		if(this->currentMedia==GPRS) {
				buffer << "<NETWORK_PROFILE>										\
							<NAME>"<< name <<"</NAME>								\
							<TYPE>"<< media <<"</TYPE>								\
							<DEVICE_NAME>"<< deviceName <<"</DEVICE_NAME> 			\
							<STARTUP_MODE>"<< startMode <<"</STARTUP_MODE> 		\
							<APN>"<< gprsAPN <<"</APN>								\
							<AUTHENTICATION>"<< gprsAuth <<"</AUTHENTICATION>   	\
							<USERNAME>"<< gprsUser <<"</USERNAME>   				\
							<PASSWORD>"<< gprsPWD <<"</PASSWORD>   					\
						</NETWORK_PROFILE>";
		}

		if(this->currentMedia==WIFI) {
				buffer << "<NETWORK_PROFILE>										\
							<NAME>"<< name <<"</NAME>								\
							<TYPE>"<< media <<"</TYPE>								\
							<DEVICE_NAME>"<< deviceName <<"</DEVICE_NAME> 			\
							<STARTUP_MODE>"<< startMode <<"</STARTUP_MODE> 		    \
							<TIMEOUT>" << tout << "</TIMEOUT>						\
							<DHCP_ENABLED>" << dhcpEnabled << "</DHCP_ENABLED>		\
							<IP_ADDRESS>" << localIP << "</IP_ADDRESS>				\
							<NETMASK>" << netmask << "</NETMASK>					\
							<GATEWAY>" << gateway << "</GATEWAY>					\
							<DNS_1>" << dns1 << "</DNS_1>							\
							<DNS_2>" << dns2 << "</DNS_2>							\
							<WLAN_NODE>												\
							<SSID>" << wifissid << "</SSID>						    \
							<KEY_MGMT>" << wifikey_mgmt <<"</KEY_MGMT>				\
							<PSK>" << wifipsk << "</PSK>							\
							</WLAN_NODE>											\
						</NETWORK_PROFILE>";
		}

	}

	LOGF_TRACE("NETWORK PROFILE = %s", buffer.str().c_str());

	hNetworkProfile = fopen(NETWORK_PROFILE_FILENAME, "w");
	if(!hNetworkProfile) {
		LOGF_TRACE("ERROR CREANDO ARCHIVO");
		return FAILURE;
	}

	fputs(buffer.str().c_str(), hNetworkProfile);
	fclose(hNetworkProfile);

	/*result = com_NetworkRestart(NETWORK_PROFILE_FILENAME, &errNo);
	if(result!=0) {
		LOGF_TRACE("ERROR - com_NetworkRestart = %d  errNo = %d", result, errNo);
		return FAILURE;
	}*/

	this->connectionHandle = com_RestartNetworkAsync(NETWORK_PROFILE_FILENAME, &errNo);

	if(!this->connectionHandle) {
		LOGF_TRACE("ERROR - com_RestartNetworkAsync errNo = %d", errNo);
		return FAILURE;
	} 


	return SUCCESS;
}


CommWrapper::COMM_RESULT CommWrapper::attachNetwork(bool asyn) {
	enum com_ErrorCodes errNo;
	int result2;

	result2 = com_NetworkRestart(NETWORK_PROFILE_FILENAME, &errNo);
	LOGF_TRACE("com_NetworkRestart = %d  errNo = %d", result2, errNo);

	if(asyn || 1) {
		this->networkHandle = com_AttachNetworkAsync(NETWORK_PROFILE_FILENAME, &errNo);
		if(errNo!=COM_ERR_NONE) {
			LOGF_TRACE("ATTACH NETWORK ERRNO = %d", errNo);
			return FAILURE;
		}
	}
	else {
		result2 = com_AttachNetwork(NETWORK_PROFILE_FILENAME, &errNo);
		if(errNo!=COM_ERR_NONE || result2!=0) {
			LOGF_TRACE("ATTACH NETWORK=NULL ERRNO = %d", errNo);
			return FAILURE;
		}
	}

	return SUCCESS;

}

CommWrapper::COMM_RESULT CommWrapper::checkNetworkStatus() {
	enum com_ErrorCodes errNo;
	com_NetworkStatus result;

	result = com_GetNetworkStatus(NETWORK_PROFILE_FILENAME, &errNo);
	if(result!=COM_NETWORK_STATUS_START) {
		LOGF_TRACE("ERROR - com_GetNetworkStatus = %d  errNo = %d", result, errNo);
		return FAILURE;
	}

	return SUCCESS;
}

std::string CommWrapper::getLocalIP() {
	struct com_IPConfig ipConfig;
	int result;
	enum com_ErrorCodes errNo;

	memset(&ipConfig, 0, sizeof(ipConfig));
	result = com_GetNetworkInfo(NETWORK_PROFILE_FILENAME, &ipConfig, &errNo);
	if(result!=0) {
		LOGF_TRACE("ERROR - com_GetNetworkInfo = %d  errNo = %d", result, errNo);
		return "";
	}

	return ipConfig.ip_addr;

}

CommWrapper::COMM_MEDIA CommWrapper:: getCurrentMedia ()
{
	LOGF_TRACE("getCurrentMedia=%d",this->currentMedia);
	return this->currentMedia;
}



int waitForData(com_ConnectHandle *handle, int writeable, unsigned int timeout) {
	enum com_ConnectionType type = com_GetConnectionType(handle, NULL);
	fd_set select_set;
	struct timeval select_timeout;
	int socket;

	if(type == COM_CONNECTION_TYPE_SSL) {
		socket = com_ConnectGetSslFD(handle, NULL);
	}
	else {
		socket = com_ConnectGetFD(handle, NULL);
	}
	select_timeout.tv_sec = timeout/1000;
	select_timeout.tv_usec = (timeout % 1000) * 1000;
	FD_ZERO(&select_set);
	FD_SET(socket, &select_set);
	if(!writeable)
		return select(socket+1, &select_set, NULL, NULL, &select_timeout);
	else
		return select(socket+1, NULL, &select_set, NULL, &select_timeout);
}


CommWrapper::COMM_RESULT CommWrapper::scanWifiNetworks(vfiipc::JSObject& jsobj) {
	enum com_ErrorCodes com_errno;
	char data[5120];

	if(com_WirelessScan(COM_WIRELESS_TYPE_WLAN, data, sizeof(data), &com_errno)){
		LOGF_TRACE("com_WirelessScan ERRNO = %d", com_errno);
		return FAILURE;
	}

    if(!jsobj.load(std::string(data))) {
		LOGF_TRACE("Error parsing WiFi survey");
		return FAILURE;
	}

    return SUCCESS;

}

