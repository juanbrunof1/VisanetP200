/*
 * CommVN.h
 *
 *  Created on: 3/8/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_COMMVN_H_
#define SRC_COMM_COMMVN_H_

#include <Comms/SerialComm.h>

using namespace core;

typedef unsigned int ErrorCodes;

class CommVN : public SerialComm {
public:

	COMM_RESULT receiveData(void *data, size_t maxLen, unsigned char startChar, unsigned char stopChar, unsigned long tout, size_t *bytesRead);
	//COMM_RESULT receiveData2(void *data, size_t maxLen, unsigned char startChar, unsigned char stopChar, unsigned long tout, size_t *bytesRead);
	COMM_RESULT receiveData3(void *bufferRead, int *bytesRead);
	COMM_RESULT sendData(const void *data, size_t len);
	COMM_RESULT sendAckData();
	COMM_RESULT sendBufferArray(const void *dataToSend, size_t dataSize);
	ErrorCodes connect(std::string serialMedia, std::string type, int timeout, std::string baudRate, std::string parity, int dataBits,
			int stopBits, std::string flowControl);
	SerialComm::COMM_RESULT disconnect();

	void flush();

	bool isDataAvailable(int tout);
	bool isConnected();


private:

};

#endif /* SRC_COMM_COMMVN_H_ */
