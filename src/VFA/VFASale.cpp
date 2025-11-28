/*
 * VFASale.cpp
 *
 *  Created on: 5/1/2017
 *      Author: GabrielaT1
 */

// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "VFASale.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"


VFASale::VFA_RESULT VFASale::formatMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	std::string msgSale;


	if (td->entryMode==td->ENTRY_MODE_MSR){
		td->setTextVar("posEntryMode","A");
	}

	if((td->entryMode==td->ENTRY_MODE_CHIP) || (td->entryMode==td->ENTRY_MODE_CTLS)){
		td->setTextVar("posEntryMode","C");
	}

	if (td->entryMode==td->ENTRY_MODE_MANUAL){
		td->setTextVar("posEntryMode","D");
	}

	msgSale = td->getTextVar("request")
						+ "terminalId="+ td->terminalID
						+ "&ccTrack2=" + td->card_track2
						+ "&posEntryMode=" + td->getTextVar("posEntryMode")
						+ "&currency=" + td->getTextVar("currency")
						+ "&amount=" + td->baseAmount
						+ "&timezone=" + td->getTextVar("timezone") +
						+ "&seller=" + td->merchantNumber
						+ "&locale=-124.1234,-123.345"
						+ "&authenticationKey=" + td->getTextVar("authenticationKey")
						+ " HTTP/1.1\r\nHost: " + td->getTextVar("priIP")
						+ "\r\nContent-Type: application/json\r\nCache-Control: no-cache\r\n\r\n";


	td->setTextVar("msgVFASale", msgSale);
	LOGF_TRACE("msgVFASale : %s" , td->getTextVar("msgVFASale").c_str());
	return SUCCESS;

}


std::string extractSale(const std::string& str, std::string beg, std::string end)
{

    std::size_t begPos ;
    if ( (begPos = (str.find(beg) + beg.length()-1)) != std::string::npos )
    {
        std::size_t endPos ;
        if ( (endPos = str.find(end, begPos)) != std::string::npos && endPos != begPos+1 ){
            return str.substr(begPos+1, endPos-begPos-1) ;
        }
    }

    return std::string() ;
}


VFASale::VFA_RESULT VFASale::parseMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);


	LOGF_TRACE("MSGVFA - SALE: %s" , td->getTextVar("msgVFASale").c_str());

	std::string delBeg = "&";
	std::string delEnd = "&authCode=";
	std::string authCode = extractSale(td->getTextVar("msgVFASale"), delEnd, delBeg).c_str();
	td->setTextVar("authCode", authCode.c_str());

	std::string delEndTS = "&transactionStatus=";
	std::string transactionStatus = extractSale(td->getTextVar("msgVFASale"), delEndTS, delBeg).c_str();
	td->setTextVar("transactionStatus", transactionStatus.c_str());

	std::string delEndError = "&error=";
	std::string error = extractSale(td->getTextVar("msgVFASale"), delEndError, delBeg).c_str();
	td->setTextVar("error", error.c_str());

	if (td->getTextVar("error").size()>2){
		td->setTextVar("error","00");
	}


	std::string delEndIssuerRC = "&issuerResponseCode=";
	std::string issuerResponseCode = extractSale(td->getTextVar("msgVFASale"), delEndIssuerRC, delBeg).c_str();
	td->setTextVar("issuerResponseCode", issuerResponseCode.c_str());

	/*transactionId*/
	std::string delEndTransactionId = "&transactionId=";
	std::string transactionId = extractSale(td->getTextVar("msgVFASale"), delEndTransactionId, delBeg).c_str();
	td->transactionId = transactionId.c_str();

	LOGF_TRACE("transactionId: %s",td->transactionId .c_str());

	std::string delEndReference = "&reference=";
	std::string reference = extractSale(td->getTextVar("msgVFASale"), delEndReference, delBeg).c_str();
	td->setTextVar("reference", reference.c_str());


	std::string delEndSequence = "&transactionSequence=";
	std::string transactionSequence = extractSale(td->getTextVar("msgVFASale"), delEndSequence, delBeg).c_str();
	td->setTextVar("transactionSequence", transactionSequence.c_str());

	std::string delEndNotes = "&notes=";
	std::string notes = extractSale(td->getTextVar("msgVFASale"), delEndNotes, delBeg).c_str();
	td->setTextVar("notes", notes.c_str());

	std::string delBrandName = "&ccBrandName=";
	std::string ccBrandName = extractSale(td->getTextVar("msgVFASale"), delBrandName, delBeg).c_str();
	td->setTextVar("ccBrandName", ccBrandName.c_str());

	std::string delAcquirerName = "&acquirerName=";
	std::string acquirerName = extractSale(td->getTextVar("msgVFASale"), delAcquirerName, delBeg).c_str();
	td->setTextVar("acquirerName", acquirerName.c_str());

	std::string delCardProductName = "&cardProductName=";
	std::string cardProductName = extractSale(td->getTextVar("msgVFASale"), delCardProductName, delBeg).c_str();
	td->setTextVar("cardProductName", cardProductName.c_str());

	std::string delAffiliation = "&affiliation=";
	std::string affiliation = extractSale(td->getTextVar("msgVFASale"), delAffiliation, delBeg).c_str();
	td->setTextVar("affiliation", affiliation.c_str());


	if (transactionStatus == "CD")
		return FAILURE;
	else{
		return SUCCESS;
	}
}





