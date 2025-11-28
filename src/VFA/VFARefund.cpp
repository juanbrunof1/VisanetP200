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
#include "VFARefund.h"
// c/c++ system headers -------	-------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

VFARefund::VFA_RESULT VFARefund::formatMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	std::string msgRefund;

	if (td->entryMode==td->ENTRY_MODE_MSR){
			td->setTextVar("posEntryMode","A");
		}

		if((td->entryMode==td->ENTRY_MODE_CHIP) || (td->entryMode==td->ENTRY_MODE_CTLS)){
			td->setTextVar("posEntryMode","C");
		}

		if (td->entryMode==td->ENTRY_MODE_MANUAL){
			td->setTextVar("posEntryMode","D");
		}

	msgRefund =	td->getTextVar("request")
				+ "terminalId="+ td->terminalID
				+ "&originalTransaction=" + td->getTextVar("originalTransaction")
				+ "&authenticationKey=" + td->getTextVar("authenticationKey")
				+ "&timezone=" + td->getTextVar("timezone")
				+ "&ccTrack2=" + td->card_track2
				+ "&posEntryMode=" + td->getTextVar("posEntryMode")
				+ "&currency=" + td->getTextVar("currency")
				+ "&amount=" + td->baseAmount
				+ "&seller=" + td->merchantNumber
				+ " HTTP/1.1\r\nHost: " + td->getTextVar("priIP")
				+ "\r\nContent-Type: application/json\r\nCache-Control: no-cache\r\n\r\n";


	td->setTextVar("msgVFARefund", msgRefund);
	return SUCCESS;
}


std::string extractRefund(const std::string& str, std::string beg, std::string end)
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


VFARefund::VFA_RESULT VFARefund::parseMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	std::string delBeg = "&";
	std::string delEnd = "transactionStatus=";
	std::string transactionStatus = extractRefund(td->getTextVar("msgVFARefund"), delEnd, delBeg).c_str();
	td->setTextVar("transactionStatus", transactionStatus.c_str());

	std::string delEndTStatus = "&transactionStatusReadable=";
	std::string transactionStatusReadable = extractRefund(td->getTextVar("msgVFARefund"), delEndTStatus, delBeg).c_str();
	td->setTextVar("transactionStatusReadable", transactionStatusReadable.c_str());

	std::string delEndNotes = "&notes=";
	std::string notes = extractRefund(td->getTextVar("msgVFARefund"), delEndNotes, delBeg).c_str();
	td->setTextVar("notes", notes.c_str());


	if (transactionStatus == "EE")
		return FAILURE;
	else{
		return SUCCESS;
	}
}

