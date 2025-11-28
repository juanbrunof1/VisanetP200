/*
 * CommVN.cpp
 *
 *  Created on: 3/8/2017
 *      Author: ArielG3
 */

#include "CommVN.h"

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <com/libcom.h>
#include <log/liblog.h>
#include <cstddef>
#include <errno.h>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <sysinfo/sysinfo.h>

// project headers -------------------------------------------------------------------------------------
#include <unistd.h>

// constants
const int kBuffSize = 1024;
const int kMaxSSLBusyTries = 3;

//Connection status
#define CONNECTED 1
#define CONNECTING 0
#define NOT_CONNECTED -1

CommVN::COMM_RESULT CommVN::receiveData(void *data,
										size_t maxLen,
										unsigned char startChar,
										unsigned char stopChar,
										unsigned long tout,
										size_t *bytesRead) {
	int result;
	enum com_ConnectionType type;
	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	size_t alreadyRead=0;
	unsigned int selectError;
	char temp[4];
	int res;
	*bytesRead = 0;
	char LRC[4];
	bool useLRC= true; //TODO POR HACER


	if(startChar && stopChar) {
		while(1) {
			res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &selectError, 0);
			if(res == 0) return TIMEOUT;
			if(res < 0) return FAILURE;

			result = com_Receive(this->connectionHandle, temp, 1, &com_errno);
			if(result != 1) return FAILURE;

			if(temp[0] == startChar){
				*((char *)data+alreadyRead) = temp[0];
				alreadyRead++;
				break;
			}
		}

		int i = 0;
		int lenData = -1;
		char first;

		while(1) {
			i++;
			res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &selectError, 0);
			if(res<=0 && alreadyRead == 1) return TIMEOUT;

			if(res<=0) break;

			result = com_Receive(this->connectionHandle, temp, 1, &com_errno);
			if(result !=1 ) return FAILURE;

			if(i == 4)
				first = temp[0];

			if(i == 5){
				lenData = temp[0];
				lenData|= (first << 8);
			}

			*((char *)data+alreadyRead) = temp[0];
			alreadyRead++;

			if(temp[0]==stopChar && i == lenData + 6) {
				break;
			}
		}

		if(useLRC) { //TODO Mover esto a los parametros del metodo
			result = com_Receive(this->connectionHandle, LRC, 1, &com_errno);
			if(result!=1) return FAILURE;

			*((char *)data+alreadyRead) = LRC[0];
			alreadyRead++;

		}

			*bytesRead = alreadyRead;

			LOGF_TRACE("RECEIVED....");
			LOGAPI_HEXDUMP_RAW_TRACE((char*)data, *bytesRead);
	}

	return SUCCESS;
}

//int sysRamUsed;
//int sysRamSize;
//int iStatus;
//iStatus = vfisysinfo::sysGetPropertyInt(vfisysinfo::SYS_PROP_HW_RAM_USED, &sysRamUsed);
//LOGF_TRACE("Info >>>>>>> SYS_PROP_HW_RAM_USED [%i]", sysRamUsed);

//receive STX, ETX and LRC, need timeout>0.
/*CommVN::COMM_RESULT CommVN::receiveData2(void *data,
										size_t maxLen,
										unsigned char startChar,
										unsigned char stopChar,
										unsigned long tout,
										size_t *bytesRead) {

	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	CommVN::COMM_RESULT result = SUCCESS;
	Type_ConnState connState = WAIT_STX;
	enum com_ConnectionType type;
	unsigned int selectError;
	size_t alreadyRead=0;
	int lenData = -1;
	char temp[4];
	int first;
	int res;

	*bytesRead = 0;
	do {

			res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &selectError, &com_errno);
			if(res > 0) {
				res = com_Receive(this->connectionHandle, temp, 1, &com_errno);

				if(res > 0) { //capturar errores? retry?..EWOULDBLOCK..leer todo junto..

					switch (connState) {

					case WAIT_STX:
						if(temp[0] == startChar){
							connState = WAIT_CMD;
							*((char *)data+alreadyRead) = temp[0];
							alreadyRead++;
						}
						break;

					case WAIT_CMD:
						*((char *)data+alreadyRead) = temp[0];
						alreadyRead++;
						if(alreadyRead == 4) connState = WAIT_LEN;
						break;

					case WAIT_LEN:
						*((char *)data+alreadyRead) = temp[0];
						alreadyRead++;
						if (alreadyRead == 5) first = temp[0];
						if (alreadyRead == 6) {
							lenData = temp[0];
							lenData|= (first << 8);
							connState = WAIT_ETX;
						}
						break;

					case WAIT_ETX:
						*((char *)data+alreadyRead) = temp[0];
						alreadyRead++;
						if ((temp[0] == stopChar) && (alreadyRead == lenData + 7)) connState = WAIT_LRC;
						break;

					case WAIT_LRC:
						connState = FRAME_COMPLETE;
						*((char *)data+alreadyRead) = temp[0];
						alreadyRead++;
						break;
					}
				}
				else  LOGF_TRACE("Error >>>>> com_Receive res %d error %d", res, com_errno);
			}
			else  LOGF_TRACE("Error >>>>> com_Select res %d error %d", res, com_errno);

	} while (res && (connState != FRAME_COMPLETE));

	if (res == 0)  result = TIMEOUT;
	if (res < 0 )  result = FAILURE;
	else {
		*bytesRead = alreadyRead;
		LOGF_TRACE("RECEIVED....");
		LOGAPI_HEXDUMP_RAW_TRACE((char*)data, *bytesRead);
	}

	return result;
}
*/

typedef enum { READ_STX, READ_MSG, READ_COMPLETE } Type_MsgState;
#define STX 0x02
//char bufferRead[kBuffSize + 1];
//receive STX and rest of message. Timeout disabled (negative).
CommVN::COMM_RESULT CommVN::receiveData3(void *data, int *bytesRead) {

    enum com_ErrorCodes com_errno = COM_ERR_NONE;
    Type_MsgState msgState = READ_STX;
	COMM_RESULT result = SUCCESS;
	char *bufferRead = (char *)data;
	unsigned int selectError;
	int iTimeout = -1; //disabled
	int iBuffSize = 1; //first read STX
	int dataRead = 0;
	int ret = -1;

		ret = com_Select(this->connectionHandle, COM_SELECT_READ, iTimeout, &selectError, &com_errno);
    	if(ret > 0) { //something to receive

    		ret = com_Receive(this->connectionHandle, bufferRead, kBuffSize - 1, &com_errno);
    		LOGF_TRACE("RECEIVE DATA 3 >>>>> com_Receive res %d error %d", ret, com_errno);
    		if(ret == 0) result = FAILURE; //No data to read
    		else if (ret == -1) result = TIMEOUT; //Timeout
    		else if (ret > 0) {
    				dataRead += ret;
    				*bytesRead = dataRead;
    				LOGF_TRACE("RECEIVED....");
#if 0//QUITAR HARD CODE
    				unsigned char Buffer[]= { 0x02, 0x49, 0x45, 0x41, 0x00, 0x7C, 0x44, 0x45, 0x53, 0x4C, 0x49, 0x43, 0x45, 0x20, 0x54, 0x41, 0x52, 0x4A, 0x45, 0x54, 0x41, 0x20, 0x4F, 0x20, 0x49, 0x4E, 0x53, 0x45, 0x52, 0x54, 0x45, 0x20, 0x43, 0x48, 0x49, 0x50, 0x20, 0x20, 0x20, 0x21, 0x06, 0x04, 0x12, 0x19, 0x46, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD7, 0x0F, 0xDF, 0x8A, 0xE9, 0x92, 0xE9, 0x65, 0xD7, 0x0F, 0xDF, 0x8A, 0xE9, 0x92, 0xE9, 0x65, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x5F, 0x2A, 0x82, 0x84, 0x95, 0x9A, 0x9C, 0x9F, 0x02, 0x9F, 0x03, 0x9F, 0x10, 0x9F, 0x1A, 0x9F, 0x26, 0x9F, 0x27, 0x9F, 0x33, 0x9F, 0x34, 0x9F, 0x36, 0x9F, 0x37, 0x9F, 0x41, 0x5F, 0x34, 0x33, 0x32, 0x30, 0x33, 0x32, 0x30, 0x51, 0x03, 0x5C };
    				dataRead = 132;
    				*bytesRead = dataRead;
    				memcpy(bufferRead, Buffer, dataRead);
    				LOGAPI_HEXDUMP_RAW_TRACE((char*)bufferRead, *bytesRead);
#endif
    			}
    	} else {
    		LOGF_TRACE("Error >>>>> com_Select res %d error %d [%s]", ret, com_errno, com_GetErrorString(com_errno));
    		result = FAILURE;
    	}


	return result;
}

static bool isCritical(com_ConnectHandle *handle,enum com_ErrorCodes com_errno) {
    enum com_ConnectionType type = com_GetConnectionType(handle, NULL);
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

CommVN::COMM_RESULT CommVN::sendAckData(){
		return this->sendData("\x06", 1);
}
CommVN::COMM_RESULT CommVN::sendData(const void *data, size_t len){
	 	 char *rBuffer;
	    ssize_t ret;
	    size_t hasSent = 0;
	    size_t gotLen = 0;
	    unsigned int selectRet;
	    int retval = -1;
	    CommVN::COMM_RESULT result = SUCCESS;
	    enum com_ErrorCodes com_errno = COM_ERR_NONE;

	    if(!this->connectionHandle || !data || len <= 0) return FAILURE;

	    rBuffer = (char *)malloc(len);
	    if(!rBuffer) return FAILURE;

	    memset(rBuffer, 0, (size_t)len);
	    while(hasSent != len) {
	        ret = com_Send(this->connectionHandle, (char*)data + hasSent, len - hasSent, &com_errno);
	        if(ret == -1) {
	            if(isCritical(this->connectionHandle, com_errno)){
	            	return FAILURE;
	            	 break;
	            }
	            if(com_Select(this->connectionHandle, COM_SELECT_WRITE, 10000, &selectRet, 0) != 1){
	            	 result = TIMEOUT;
	            	 break;  // timeout
	            }
	            continue;  // writeable again
	        }
	        hasSent += ret;
	        LOGF_TRACE("@@ %d bytes sent", hasSent);
	    }

	    return result;
}


CommVN::COMM_RESULT CommVN::sendBufferArray(const void *dataToSend, size_t dataSize) {
#if 0
	int result;
	size_t offset=0;
	size_t totalLen=0;
	unsigned char LRC=0;
	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	unsigned int selectError;
	unsigned char *formattedData;

	if(!this->connectionHandle) return FAILURE;
	if(!dataSize) return FAILURE;


	formattedData = new unsigned char[dataSize+4];
	if(!formattedData) return FAILURE;


	totalLen = dataSize;

	memcpy(&formattedData[offset], dataToSend, dataSize);

    result = com_Send(this->connectionHandle, (char*)formattedData, totalLen, &com_errno);

	LOGF_TRACE("SENT....");
	LOGAPI_HEXDUMP_RAW_TRACE((char*)formattedData, totalLen);

    delete[] formattedData;

    if(result==-1) {
    	/*Output buffer is full, so wait until writeable*/
        result = com_Select(this->connectionHandle, COM_SELECT_WRITE, 10000, &selectError, 0);
    	if(result <= 0) {
        	// TODO: set global error
        	return FAILURE;
        }
    }


    return SUCCESS;
#else
	const char *data = (const char*)dataToSend;
    ssize_t ret = 0;
    CommVN::COMM_RESULT result = SUCCESS;
    com_ErrorCodes com_errno = COM_ERR_NONE;

    int hasSent = 0, len = dataSize;
    int SSLBusyRetries = kMaxSSLBusyTries;

    LOGF_TRACE("toSend lenght: %d", dataSize);
    while (hasSent != len) {
        LOGF_TRACE("hasSent: %d to sent %d", hasSent, len - hasSent);
        LOGAPI_HEXDUMP_TRACE("Sending packet:", (data + hasSent), len - hasSent);
        ret = com_Send(connectionHandle, data + hasSent, len - hasSent, &com_errno);
        LOGF_TRACE("sending ret: %s, [%d]\n", com_GetErrorString(com_errno), com_errno);
        if (ret == -1) {
            LOGF_ERROR("sending error: %s, [%d]\n", com_GetErrorString(com_errno), com_errno);
            if (com_errno == COM_ERR_CON_SSL_BUSY && --SSLBusyRetries) {
                // In Cobra solution, we are getting this error code when data passed to com_Send() is larger than 8000 bytes.
                // Note, data will not be resend from beginning, but from the point where this error was thrown.
                continue;
            } else if (com_errno > COM_SYSTEM_ERRNO_BASE
                       && ((com_errno - COM_SYSTEM_ERRNO_BASE == EAGAIN) || (com_errno - COM_SYSTEM_ERRNO_BASE == EWOULDBLOCK))) {
                //Timeout or error while waiting for buffer to be cleared
                if (waitForData(1, 10000) <= 0){
                    result = TIMEOUT;
                    break;
                }
            } else {
                //Critical error
                break;
            }
        } else if (ret == 0) {
            //Timeout or error while waiting for buffer to be cleared
            if (waitForData(1, 20000) <= 0) {
                LOGF_ERROR("sending error: timeout");
                result = TIMEOUT;
                break;
            }
        }
        if (ret > 0) {
            hasSent += ret;
            LOGF_TRACE("sended: %d", hasSent);
        }
    }
    if (hasSent != len) {
        result = FAILURE;
    }

    return result;
#endif
}


void myCallbackConnect(enum com_ConnectionEvent event, enum com_ConnectionType type, const void *data, void *priv, enum com_ErrorCodes com_errno) {

	int inStatus;
	
	// jbf 20200727 reactivate a LOG
	LOGF_TRACE("CONN EVT = %d", event);
	
	switch(event)
	{
		case COM_EVENT_CONNECTION_ESTABLISHED:
			LOGF_TRACE("Connection established!");
			inStatus = CONNECTED;
			break;
		case COM_EVENT_CONNECTION_NEXT:
			LOGF_TRACE("Trying new connection");
			inStatus = CONNECTING;
			break;
		case COM_EVENT_CONNECTION_FAILED:
			LOGF_TRACE("Connection failed %d: %s", com_errno, com_GetErrorString(com_errno));
			
			/*
			// jbf 20200729
			if (63 == com_errno) { // Connection cable is unplugged
				//setCablePlugged(); // TODO definir en ECRClient....
			}
			*/
			
			inStatus = NOT_CONNECTED;
			break;
		case COM_EVENT_PROFILE_FAILED:
			LOGF_TRACE("Entire profile failed %d: %s", com_errno, com_GetErrorString(com_errno));
			inStatus = NOT_CONNECTED;
			break;
		default:
			LOGF_TRACE("COM EVENT %d - errno %d, %s", event, com_errno, com_GetErrorString(com_errno));
			inStatus = NOT_CONNECTED;
			break;

	}

	if(priv != NULL)
	{
		//If priv parameter is not NULL, it means that the cb function was called from
		//com_ConnectAsync, so priv is updated with the status of the connection
		*((int *)priv)=inStatus;
	}

}

ErrorCodes CommVN::connect(std::string serialMedia, std::string type, int timeout, std::string baudRate, std::string parity, int dataBits,
		int stopBits, std::string flowControl) {
	enum com_ErrorCodes com_errno;

	createSerialProfile(serialMedia, type, timeout, baudRate, parity, dataBits,stopBits, flowControl);

	//this->connectionHandle = com_Connect(SERIAL_PROFILE_FILENAME, NULL, NULL, 10000, &com_errno);
	this->connectionHandle = com_Connect(SERIAL_PROFILE_FILENAME, myCallbackConnect, NULL, 10000, &com_errno);
	return com_errno;

}


SerialComm::COMM_RESULT CommVN::disconnect() {
	if(this->connectionHandle) {
		this->flush();
		com_ConnectClose(this->connectionHandle, NULL);
		this->connectionHandle = NULL;
	}
	return SUCCESS;
}


void CommVN::flush() {
	char temp[5];
	int result=0;

	enum com_ErrorCodes com_errno = COM_ERR_NONE;

	do {
		result = com_Receive(this->connectionHandle, temp, 1, &com_errno);
	} while(result>0);

}


bool CommVN::isConnected() {
	com_ErrorCodes selectError;
	unsigned int flagsOut=0;
	int res = com_Select(this->connectionHandle, COM_SELECT_READ|COM_SELECT_WRITE, 30, &flagsOut, &selectError);
	LOGF_TRACE("ISCONNECTED - COMSELECT = %d  flagsOut = %d (err: %d)", res, flagsOut, selectError);
	if(res==-1) return false;
	if(selectError!=0) return false;
	return true;
}

bool CommVN::isDataAvailable(int tout) {
	com_ErrorCodes selectError;
	unsigned int flagsOut;
	int res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &flagsOut, &selectError);
	//LOGF_TRACE("DATA AVAILABLE - COMSELECT = %d (err: %d)", res, selectError);
	if(res <= 0 || selectError!=0) {
		//LOGF_TRACE("DATA AVAILABLE - COMSELECT = %d (err: %d)", res, selectError);
		return false;
	}
	return true;
}
