/*
 * VFACancel.cpp
 *
 *  Created on: 24/1/2017
 *      Author: GabrielaT1
 */

// precompiled header
#include "../pch.h"
#include <regex.h> // second solution
#include <string.h>
// related header --------------------------------------------------------------------------------------
#include "VFACancel.h"
// c/c++ system headers -------	-------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

VFACancel::VFA_RESULT VFACancel::formatMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	std::string msgCancel;

	msgCancel =	td->getTextVar("request")
				+ "terminalId="+ td->terminalID
				+ "&reference=" +
				+ "&originalTransaction=" + td->relatedTrx->transactionId
				+ "&timezone=" + td->getTextVar("timezone")
				+ "&authenticationKey=" + td->getTextVar("authenticationKey")
				+ " HTTP/1.1\r\nHost: " + td->getTextVar("priIP")
				+ "\r\nContent-Type: application/json\r\nCache-Control: no-cache\r\n\r\n";


	td->setTextVar("msgVFACancel", msgCancel);
	return SUCCESS;
}


std::string extractCancel(const std::string& str, std::string beg, std::string end)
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


VFACancel::VFA_RESULT VFACancel::parseMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	std::string delBeg = "&";
	std::string delEnd = "transactionStatus=";
	std::string transactionStatus = extractCancel(td->getTextVar("msgVFACancel"), delEnd, delBeg).c_str();
	td->setTextVar("transactionStatus", transactionStatus.c_str());

	std::string delEndError = "&error=";
	std::string error = extractCancel(td->getTextVar("msgVFACancel"), delEndError, delBeg).c_str();
	td->setTextVar("error", error.c_str());

	if (td->getTextVar("error").size()>2){
			td->setTextVar("error","00");
	}

	std::string delEndNotes = "&notes=";
	std::string notes = extractCancel(td->getTextVar("msgVFACancel"), delEndNotes, delBeg).c_str();
	td->setTextVar("notes", notes.c_str());


	/*transactionId*/
	std::string delEndTransactionId = "&transactionId=";
	std::string transactionId = extractCancel(td->getTextVar("msgVFASale"), delEndTransactionId, delBeg).c_str();
	//td->setTextVar("transactionId", transactionId.c_str());
	td->transactionId = transactionId.c_str();


	if (transactionStatus == "RD")
		return FAILURE;
	else{
		td->setTextVar("transactionStatus", transactionStatus);
		return SUCCESS;
	}



}

