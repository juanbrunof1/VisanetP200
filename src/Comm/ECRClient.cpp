/*
 * ECRClient.cpp
 *
 *  Created on: 6/6/2017
 *      Author: ArielG3
 */

#include "ECRClient.h"

#include <iostream>
#include <cstring>
#include <string>
#include <cstdio>
#include <log/liblog.h>
#include <memory>
#include <stdlib.h>
#include <sstream>
#include "../Utils/Utils.h"

#include "ECR.h"
#include "CommVN.h"

ECRClient *ECRClient::s_instance = 0;

int ECRClient::init(void) {
	this->ecrComms = new CommVN();
	return 1;
}

int ECRClient::connect(std::string port) {
	LOGF_TRACE("***************Abriendo conexxion desde el Agente***************");
	int result = this->ecrComms->connect(port,"RAW_SERIAL" ,60000,"115200","none",8,1,"none");

	switch(result){
		case 0:
		case 5:
		case 40:
			this->isconnected = true;
			break;
		default:
			this->isconnected = false;
	}

	//LOGF_TRACE("CONNECT result %d, isConnected[%s]", result, this->isconnected?"true":"false");
	return result;
}

int ECRClient::receive(int tout) {
	//size_t size=0;
	int size=0;
	int result;

	LOGF_TRACE("ECRClient::receive(");
	memset(data,0,sizeof(data));
	//result = this->ecrComms->receiveData2(data,200,STX,ETX,tout,&size);
	result = this->ecrComms->receiveData3(data,&size);
	LOGF_TRACE("CODIGO RECIBIDO ***RESULT*** : %d", result);
	LOGF_TRACE("ECRClient::receive[%d]", size);
	LOGAPI_HEXDUMP_RAW_TRACE((char*)data, size);
	if ((result == 2)||(result == 1)) result = 1;
	else if (0x00 == *data || NAK == *data || ACK == *data)
		result = 1;

	return result;
}

int ECRClient::disconnect() {
	LOGF_TRACE("***************Cerrando conexxion desde el Agente***************");
	this->isconnected = false;
	return this->ecrComms->disconnect();
}

int ECRClient::send(unsigned char* sendBuf) {
	int bufLen;
	int i;
	int ResendPacket;
	int errcode=0;
	size_t size=0;
	unsigned char RECVBUF1[512];

	//this->ecrComms->flush();

	ResendPacket = 1;
	bufLen = sizeof( RECVBUF1);
	memset( RECVBUF1, 0x00, sizeof( RECVBUF1) );

	for (i = 0; i < 3; i++) {

		if (ResendPacket) {
			//SEND THE RESPONSE
			//this->ecrComms->sendACK();
			//sleep(1)
			unsigned int lengthEOT = Utils::lenEOT(sendBuf);
			//std::copy(&sendBuf[0], &sendBuf[0] +  lengthEOT, &sendBuf[1]);
			//sendBuf[0]=0x06;

			if(errcode=this->ecrComms->sendBufferArray(sendBuf, lengthEOT)!= 0) {
				//return errcode;
			}
			ResendPacket  = 0;
		}

//		if( memcmp(sendBuf + 1, "\x49\x45\x31", 3) != 0)
//		{
//			//RECIVIENDO RESPUESTA
//			this->ecrComms->receive(RECVBUF1,100,NULL,NULL,false,false,500,0,&size);
//
//			if (ACK==RECVBUF1[0]) { // ack received?
//				i = 4;				// yes, ack received
//				break;              // exit for
//			} else if (NAK == RECVBUF1[0]) { // nak was received?
//				//ShowInfoMsg( ECR_NakReceived, N_Comms ); // show message "receiving nak"
//				bufLen = sizeof( RECVBUF1);
//				memset( RECVBUF1, 0x00, sizeof( RECVBUF1) );
//				ResendPacket = 1;
//			} else if (0x00 != RECVBUF1[0]) {   // something received?  probably garbage
//				//ShowInfoMsg( ECR_UnknownFmt, N_Comms );	// show message "receiving nak"
//				// display unknown message
//				bufLen = sizeof( RECVBUF1);
//				memset( RECVBUF1, 0x00, sizeof( RECVBUF1) );
//				ResendPacket = 0;                       // wait other 5 seconds, do not resend
//				errcode = 1;
//			} else {
//				//			LOGF_TRACE("*/*/*/*/*/NO HAY RESPUESTA DEL ENVIO/*/*/*/*/*/*/*");// buffer is empty and SDK_RS232Read returned an error
//				i = 4;              // let's end this thing
//				break;              // exit for
//			}
//		}
//		else
			break;
	}// for i

	return errcode;
}

int ECRClient::sendByte(char* hex) {
	//this->ecrComms->send(hex, 1, NULL,NULL,false,false);
	this->ecrComms->sendData(hex, 1);
}

bool  ECRClient::isConnected() const{
	//return this->isconnected;
	return this->ecrComms->isConnected();
}

void ECRClient::flush() {
	this->ecrComms->flush();
}

bool ECRClient::isDataAvailable(int tout) {
	return this->ecrComms->isDataAvailable(tout);
}

// jbf 20200729
bool  ECRClient::isCablePlugged() const{
	return this->cableplugged;
}

// jbf 20200729
void ECRClient::setCablePlugged(bool plugged) {
	this->cableplugged = plugged;
}
