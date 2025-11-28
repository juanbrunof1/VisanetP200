/*
 * VFAAck.cpp
 *
 *  Created on: 18/1/2017
 *      Author: GabrielaT1
 */

// precompiled header
#include "../pch.h"
#include <regex.h> // second solution
#include <string.h>
// related header --------------------------------------------------------------------------------------
#include "VFAAck.h"
// c/c++ system headers -------	-------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

VFAAck::VFA_RESULT VFAAck::formatMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	std::string msgAuth;


	msgAuth =
			td->getTextVar("request") +
			"transactionStatus="+ td->getTextVar("transactionStatus") +
			"&timezone="+ td->getTextVar("timezone") +
			"&authCodeEMV=" +
			"&terminalId=" + td->terminalID +
			"&authenticationKey=" + td->getTextVar("authenticationKey") +
			"&transactionId=" + td->transactionId.c_str() +
			" HTTP/1.1\r\nHost: " + td->getTextVar("priIP") +
			"\r\nContent-Type: application/json\r\nCache-Control: no-cache\r\n\r\n";

	td->setTextVar("msgVFAAck", msgAuth);
	LOGF_TRACE("msgVFAAck : %s" , td->getTextVar("msgVFAAck").c_str());
	return SUCCESS;

}


std::string extractACK(const std::string& str, std::string beg, std::string end)
{
    std::size_t begPos ;
    if ( (begPos = (str.find(beg) + beg.length()-1)) != std::string::npos )
    {
    	std::size_t endPos ;
        if ( (endPos = str.find(end, begPos)) != std::string::npos && endPos != begPos+1 )
            return str.substr(begPos+1, endPos-begPos-1) ;
    }

    return std::string() ;
}



VFAAck::VFA_RESULT VFAAck::parseMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	LOGF_TRACE("RESPUESTA : %s" , td->getTextVar("msgVFAAck").c_str());
	std::string delBeg = "&";

	if ((td->trxType == TransactionData::TRX_TYPE_SALE) ||(td->trxType == TransactionData::TRX_TYPE_SALE_CTLS))	{
		std::string delEnd = "&transactionStatus=";
		std::string transactionStatus = extractACK(td->getTextVar("msgVFAAck"), delEnd, delBeg).c_str();

		std::string delAuthCode = "&authCode=";
		std::string authCode = extractACK(td->getTextVar("msgVFAAck"), delAuthCode, delBeg).c_str();
		td->setTextVar("F37", authCode);


		std::string delQPS = "&qps=";
		std::string qps = extractACK(td->getTextVar("msgVFAAck"), delQPS, delBeg).c_str();
		td->setIntVar("qps", atoi(qps.c_str()));

		if (transactionStatus == "CA")
				return FAILURE;
			else{
				td->setTextVar("transactionStatus", transactionStatus);
				return SUCCESS;
			}

	}
	else{
		if (td->trxType == TransactionData::TRX_TYPE_VOID_SALE){
			std::string delEnd = "transactionStatus=";
			std::string transactionStatus = extractACK(td->getTextVar("msgVFAAck"), delEnd, delBeg).c_str();

			std::string delTStatus = "transactionStatusReadable=";
			std::string transactionStatusReadable = extractACK(td->getTextVar("msgVFAAck"), delTStatus, delBeg).c_str();

			if (transactionStatus == "RD")
				return FAILURE;
			else{
				td->setTextVar("transactionStatus", transactionStatus);
				td->setTextVar("transactionStatusReadable", transactionStatusReadable);
				return SUCCESS;
			}
		}
	}
}





