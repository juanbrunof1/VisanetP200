/*
 * ECRClient.h
 *
 *  Created on: 6/6/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_ECRCLIENT_H_
#define SRC_COMM_ECRCLIENT_H_

#include <string>

class CommVN;

class ECRClient {
public:

	static ECRClient *instance() {
		if (!s_instance)
			s_instance = new ECRClient;
		return s_instance;
	}

	int init();
	int connect(std::string port="USBD");
	int disconnect();
	int receive(int tout);
	int send(unsigned char *sendBuf);
	int sendByte(char* hex);
	unsigned char * getData() { return data; }
	bool isConnected() const;
	void flush();
	bool isDataAvailable(int tout);
	
	// jbf 20200729
	bool isCablePlugged() const;
	void setCablePlugged(bool plugged);
		
private:
	// jbf 20200729 
	//ECRClient():ecrComms(0), isconnected(false) {};
	ECRClient():ecrComms(0), isconnected(false), cableplugged(false) {};

	static ECRClient *s_instance;
	unsigned char data[2048];
	CommVN * ecrComms;
	bool isconnected;
	
	// jbf 20200729 
	bool cableplugged;
};


#endif /* SRC_COMM_ECRCLIENT_H_ */
