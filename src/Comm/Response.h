/*
 * Response.h
 *
 *  Created on: 20/6/2017
 *      Author: ArielG3
 */

#ifndef SRC_COMM_RESPONSE_H_
#define SRC_COMM_RESPONSE_H_

#include "../TransactionData.h"

class Response {
public:
	Response( );
	virtual ~Response( );

	virtual bool packECRmsg(unsigned char *sendbuf, int index, TransactionData* td);
	virtual bool packECRhdr( char* bufHDR );
	virtual bool packECReot(int indexData);

private:
	void packDataCMDConfig( TransactionData* td );
	void packDataCMDPromMessage( TransactionData* td );
	void packDataCMDCardRemove( TransactionData* td );
	void packDataCMDOnlineTransactionStatus( TransactionData* td );
	void packDataCMDPurchaseItem( TransactionData* td );
	void packDataCMDPromMessageManual( TransactionData* td );
	void packDataCMDPromMessageBanda( TransactionData* td );
	void packDataCMDPromMessageChipCTLS( TransactionData* td );
	void packDataCMDInjectMasterKey( TransactionData* td );
	void packDataCMDSignature( TransactionData* td );
	void packDataCMDPromMessageTimeout( TransactionData* td );
	void packDataCMDPromMessageCTLSBanda( TransactionData* td );
	void packDataCMDEditConfig( TransactionData* td );
	void packDataCMDDSP( TransactionData* td );
	void packDataCMDRDR( TransactionData* td );
	std::string maskPAN(std::string PAN);

	int _index;
	unsigned char* _SENDBUF;
};

#endif /* SRC_COMM_RESPONSE_H_ */
