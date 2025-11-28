// related header --------------------------------------------------------------------------------------
#include "SerialComm.h"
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

// project headers -------------------------------------------------------------------------------------
#include "../Application/Error.h"
#include "../Utils/utils.h"
#include <unistd.h>

using namespace core;

SerialComm::COMM_RESULT SerialComm::open(std::string serialMedia, std::string type, int timeout, std::string baudRate, std::string parity, int dataBits,
		int stopBits, std::string flowControl) {
	enum com_ErrorCodes com_errno;

	//com_Init(NULL);
	createSerialProfile(serialMedia, type, timeout, baudRate, parity, dataBits,stopBits, flowControl);

	this->connectionHandle = com_Connect(SERIAL_PROFILE_FILENAME, NULL, NULL, 10000, &com_errno);

	if (com_errno != COM_ERR_NONE){
		return FAILURE;
	}

	return SUCCESS;

}

SerialComm::COMM_RESULT SerialComm::close() {
	if(this->connectionHandle) {
		com_ConnectClose(this->connectionHandle, NULL);
		this->connectionHandle = NULL;
	}
	return SUCCESS;
}

void SerialComm::createSerialProfile(std::string serialMedia, std::string type, int timeout, std::string baudRate, std::string parity, int dataBits,
		int stopBits, std::string flowControl){
	FILE* hConnProfileFile;
	std::stringstream buffer;

	buffer << "<CONNECTION_PROFILE>"
	    "<CONNECTION>"
	        "<TYPE>"<< type <<"</TYPE>"
	        "<SERIAL_PORT>" << serialMedia << "</SERIAL_PORT>"
	        "<TIMEOUT>"<< timeout <<"</TIMEOUT>"
	        "<BAUDRATE>"<< baudRate <<"</BAUDRATE>"
	        "<PARITY>"<< parity <<"</PARITY>"
	        "<DATABITS>"<< dataBits <<"</DATABITS>"
	        "<STOPBITS>"<< stopBits <<"</STOPBITS>"
	        "<FLOWCONTROL>"<< flowControl <<"</FLOWCONTROL>"
	    "</CONNECTION>"
	"</CONNECTION_PROFILE>";

	LOGF_TRACE("PROFILE = %s", buffer.str().c_str());

	hConnProfileFile = fopen(SERIAL_PROFILE_FILENAME, "w");

	if(!hConnProfileFile) {
		LOGF_TRACE("ERROR CREANDO ARCHIVO");
		return;
	}

	fputs(buffer.str().c_str(), hConnProfileFile);
	fclose(hConnProfileFile);

}

SerialComm::COMM_RESULT SerialComm::send(const void *data, size_t len, unsigned char startChar, unsigned char stopChar, bool useLenHeader, bool calculateLRC) {
	int result;
	size_t offset=0;
	size_t totalLen=0;
	unsigned char LRC=0;
	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	unsigned int selectError;
	unsigned char *formattedData;

	if(!this->connectionHandle) return FAILURE;
	if(!len) return FAILURE;


	formattedData = new unsigned char[len+4];
	if(!formattedData) return FAILURE;

	if(useLenHeader) {
		formattedData[0] = (len & 0xFF00)<<8;
		formattedData[1] = len & 0xFF;
		offset+=2;
		totalLen = len+2;
	}
	else if(startChar && stopChar) {
		formattedData[0] = startChar;
		offset++;
		formattedData[offset+len] = stopChar;
		totalLen = len+2;
	}
	else {
		// No se agrega ni len ni start/stop
		totalLen = len;
	}

	memcpy(&formattedData[offset], data, len);

	if(calculateLRC) {
		LRC = utils::calculateLRC(&formattedData[1], totalLen-1);
		totalLen++;
		formattedData[totalLen-1] = LRC;
	}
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

}

int SerialComm::waitForData(int writeable, unsigned int timeout) {
/*
	fd_set select_set;
	struct timeval select_timeout;
	int socket;


	socket = com_ConnectGetFD(this->connectionHandle, NULL);

	select_timeout.tv_sec = timeout/1000;
	select_timeout.tv_usec = (timeout % 1000) * 1000;
	FD_ZERO(&select_set);
	FD_SET(socket, &select_set);
	if(!writeable)
		return select(socket+1, &select_set, NULL, NULL, &select_timeout);
	else
		return select(socket+1, NULL, &select_set, NULL, &select_timeout);*/
	return 1;
}

//TODO : Sobrecargar para usar start/stop o lenHeader
SerialComm::COMM_RESULT SerialComm::receive	(	void *data,
												size_t maxLen,
												unsigned char startChar,
												unsigned char stopChar,
												bool useLenHeader,
												bool useLRC,
												unsigned long tout,
												unsigned char retries,
												size_t *bytesRead) {
	int result;
	enum com_ErrorCodes com_errno = COM_ERR_NONE;
	//char *buffer = (char *)data;
	size_t alreadyRead=0;
	size_t reportedLen=0;
	unsigned int selectError;
	char temp[4];
	int res;
	*bytesRead = 0;
	unsigned char LRC=0;
	if(useLenHeader) {
		res = com_Select(this->connectionHandle, COM_SELECT_READ, 10000, &selectError, 0);
		if(res<=0) return TIMEOUT;
		result = com_Receive(this->connectionHandle, temp, 2, &com_errno);
		if(result!=2) return FAILURE;

		reportedLen = temp[1];
		reportedLen|= (temp[0] << 8);

		//LOGF_TRACE("REPORTED LEN = %d", reportedLen);

		while(1) {
			res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &selectError, 0);
			if(res<=0) return TIMEOUT;

			result = com_Receive(this->connectionHandle, (char *)data + alreadyRead, reportedLen - alreadyRead, &com_errno);
			switch(result) {
				case -1:
					return FAILURE;
				case 0:
					return TIMEOUT;

			}
			alreadyRead += result;
			if(alreadyRead>=reportedLen) {
				*bytesRead=alreadyRead;
				LOGF_TRACE("RECEIVED....");
				LOGAPI_HEXDUMP_RAW_TRACE((char*)data, *bytesRead);
				return SUCCESS;
			}
		}
	}
	else if(startChar && stopChar) {
		while(1) {
			res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &selectError, 0);
			if(res<=0){
				return TIMEOUT;
			}
			result = com_Receive(this->connectionHandle, temp, 1, &com_errno);
			if(result!=1) return FAILURE;
			if(temp[0]==startChar){
				*((char *)data+alreadyRead) = temp[0];
				alreadyRead++;
				break;
			}

		}
		while(1) {
			res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &selectError, 0);
			if(res<=0 && alreadyRead == 1) return TIMEOUT;
			if(res<=0) break;
			result = com_Receive(this->connectionHandle, temp, 1, &com_errno);
			if(result!=1) return FAILURE;
			if(temp[0]==stopChar) break;
			*((char *)data+alreadyRead) = temp[0];
			alreadyRead++;
		}
		*bytesRead = alreadyRead;

		if(useLRC) {
			result = com_Receive(this->connectionHandle, &LRC, 1, &com_errno);
			if(result!=1) return FAILURE;
			//TODO : Check LRC / retries
			core::utils::calculateLRC(&LRC, 1);
		}

		LOGF_TRACE("RECEIVED....");
		LOGAPI_HEXDUMP_RAW_TRACE((char*)data, *bytesRead);
	}

	else {
		result = 0;
		alreadyRead = 0;
		while(1){
			res = com_Select(this->connectionHandle, COM_SELECT_READ, tout, &selectError, 0);
			if(res<=0 && alreadyRead == 0) return TIMEOUT;
			if(res<=0) break;
			result = com_Receive(this->connectionHandle, (char *)data + alreadyRead, maxLen - alreadyRead, &com_errno);
			if(result <= 0) return FAILURE;
			alreadyRead += result;
		}
		LOGF_TRACE("RECEIVED....");
		LOGAPI_HEXDUMP_RAW_TRACE((char*)data, result);
	}

	return SUCCESS;

}


SerialComm::COMM_RESULT SerialComm::sendACK() {
	return this->send("\x06", 1, 0, 0, 0, 0);
}

SerialComm::COMM_RESULT SerialComm::sendEOT() {
	return this->send("\x04", 1, 0, 0, 0, 0);
}

SerialComm::COMM_RESULT SerialComm::waitACK(unsigned long tout) {
	COMM_RESULT result;
	char oneChar=0;
	size_t bytesRead=0;

	result = this->receive(&oneChar, 1, 0, 0, false, false, tout, 1, &bytesRead);
	if(result!=SUCCESS) return result;

	if(oneChar!=0x06) return FAILURE;

	return SUCCESS;


}

