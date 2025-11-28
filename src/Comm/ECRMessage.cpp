/*
 * ECRMessage.cpp
 *
 *  Created on: 2/6/2017
 *      Author: ArielG3
 */

#include "ECRMessage.h"
#include "Response.h"
#include "Request.h"
#include "../Utils/Utils.h"
#include "ECR.h"

#include <memory>
#include <stdlib.h>
#include <cstdio>
#include <log/liblog.h>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

ECRMessage::ECRMessage( TransactionData* td ) {
	this->td = td;
	this->request = new Request();
	this->response = new Response();
}

ECRMessage::~ECRMessage() {
	delete this->request;
	delete this->response;
}

int ECRMessage::receiveRequest( unsigned char* readBuffer ) {

	ECRCode result;
	LOGF_TRACE("Longitud del pakete: %d", Utils::lenEOT(readBuffer));

	result = checkPackage(readBuffer, Utils::lenEOT(readBuffer));

	LOGF_TRACE("RESULT ReceiveRequest: %d", result);
	LOGF_TRACE("******* Buffer RECIBIDO: %s", readBuffer);

	switch(result){
		case ECR_CONTINUE:

			if((CommandType) request->unpackEcrHdr(readBuffer,  1 /*index indice del Header*/ , this->td) )
				request->unpackFielDataMsg(readBuffer,  3 /*index indice de la Data*/,  this->td);
//				request->unpackField(readBuffer,  1 /*index indice de la Data*/,  this->td);

			break;
		default:
			//LOGF_TRACE("File: %s, line %d, %d Package", __FILE__, __LINE__, ckeckResult);
			break;
	}

	return result;
}

unsigned char* ECRMessage::sendResponse( TransactionData* td ) {

	//MSG = STX + TIPO_MSG + LONG_DATA + DATA + ETX + LRC
	// Yes; clear out Transmit Buffer
	memset(SENDBUF,0, sizeof( SENDBUF ) );

	if( !(response->packECRmsg(SENDBUF, 1 /*index del Header*/ , td)) ) {
		//COMANDO NO EMPAQUETADO
		LOGF_TRACE("COMANDO NO EMPAQUETADO");
	}
	return SENDBUF;
}

ECRCode ECRMessage::checkPackage(unsigned char *buf,  unsigned int bufLen) {

	if (0x00 == *buf) { // we haven't received anything
		LOGF_TRACE("WE HAVEN'T RECEIVED ANYTHING");
		return(ECR_SUCCESS);
	}

	//		LOGAPI_HEXDUMP_RAW_TRACE((char*)SENDBUF, lenEOT(SENDBUF));
	if ((STX == *buf) && (ETX == *(buf + bufLen - 2))) {
		if (bufLen < 3){
			LOGF_TRACE("********************BAD PACKET*****************");
			return(ECR_BAD_PKT);
		}

		if (checkLRC(buf, bufLen)){
			LOGF_TRACE("********************BAD LRC********************");
			return(ECR_BAD_LRC);
		}

		if (checkMsg(buf)){ // 0=good pkt
			LOGF_TRACE("********************BAD PACKET FORMAT**********");
			return(ECR_BAD_FMT);    // BAD packet format
		}

		//PACKAGE OK
		LOGF_TRACE("************************PACKAGE OK******************");
		return ECR_CONTINUE;
	}
	else{
		if (NAK == *buf){
			LOGF_TRACE("********************NACK RECEIVED***************");
			return(ECR_NAK_RCVD); // NAK RECEIVED
		}
		else{
			LOGF_TRACE("********************bad packet******************");
			return(ECR_WRNG_PKT); // bad packet
		}
	}
}

int ECRMessage::checkLRC(unsigned char *pucBuf,  unsigned int uiLen) {

    unsigned char ucLocalLRC;

    /* Exclude STX & LRC  */
    ucLocalLRC = ucCalcLRC (pucBuf + 1, uiLen - 1);

    if (ucLocalLRC != pucBuf[uiLen]) {
        return 1; // bad lrc
    }
    return 0;   //  good lrc
}

unsigned char ECRMessage::ucCalcLRC(unsigned char *pucBuf,  unsigned int uiPktSize) {

    unsigned char ucLRC = pucBuf[0];
    unsigned int uiCount = 1;

    while (uiCount < uiPktSize) {
        ucLRC ^= pucBuf[uiCount];
        uiCount ++;
    }
    return(ucLRC);
}

int ECRMessage::checkMsg(unsigned char *recvbuf) {
	int index = 1;

	//Valida Lenght of the Message Data
	if (memcmp(recvbuf + index, "\x00\x00", 2) == 0) {
		return(1);
	}

	return(0);
}
