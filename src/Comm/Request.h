/*
 * Request.h
 *
 *  Created on: 16/6/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_REQUEST_H_
#define SRC_COMM_REQUEST_H_

#include "../TransactionData.h"

class CommandFactory;

class Request {
public:
	Request();
	virtual ~Request();

	virtual int unpackEcrHdr( unsigned char *recvbuf, int index, TransactionData* td );
	virtual void unpackFielDataMsg( unsigned char *recvbuf, int index, TransactionData* td );
	virtual void unpackField( unsigned char *recvbuf, int index, TransactionData* td );

private:
	void unpackDataCMDConfig( unsigned char *recvbuf , int index, TransactionData* td );
	void unpackDataCMDPrompMessage( unsigned char *recvbuf , int index, TransactionData* td );
	void unpackDataCMDOnlineTransactionStatus( unsigned char *recvbuf , int index,  TransactionData* td );
	void unpackDataCMDCardRemove( unsigned char *recvbuf , int index, TransactionData* td );
	void unpackDataCMDPurchaseItem( unsigned char *recvbuf , int index, TransactionData* td );
	void unpackDataCMDInjectMasterKey( unsigned char *recvbuf , int index, TransactionData* td );
	void unpackDataCMDSignature( unsigned char *recvbuf , int index, TransactionData* td );
	void unpackDataCMDEditConfig( unsigned char *recvbuf , int index, TransactionData* td );
	void unpackDataCMDDSP(unsigned char *recvbuf , int index, TransactionData* td);
	void unpackDataCMDRDR(unsigned char *recvbuf , int index, TransactionData* td);

	CommandFactory* _factory;
};

#endif /* SRC_COMM_REQUEST_H_ */
