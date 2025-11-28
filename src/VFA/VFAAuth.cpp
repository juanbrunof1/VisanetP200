/*
 * VFAAuth.cpp
 *
 *  Created on: 5/1/2017
 *      Author: GabrielaT1
 */

// precompiled header
#include "../pch.h"
#include <regex.h> // second solution
#include <string.h>
// related header --------------------------------------------------------------------------------------
#include "VFAAuth.h"
// c/c++ system headers -------	-------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

VFAAuth::VFA_RESULT VFAAuth::formatMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	std::string msgAuth;

	msgAuth =
			td->getTextVar("request") + "password="
					+ td->getTextVar("passwordWeaver") + "&terminalId="
					+ td->terminalID + "&user=" + td->getTextVar("userWeaver")
					+ " HTTP/1.1\r\nHost: " + td->getTextVar("priIP")
					+ "\r\nContent-Type: application/json\r\nCache-Control: no-cache\r\n\r\n";

	td->setTextVar("msgVFA", msgAuth);
	return SUCCESS;

}


std::string extract(const std::string& str, std::string beg, std::string end)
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



VFAAuth::VFA_RESULT VFAAuth::parseMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	std::string delBeg = "&";
	std::string delEnd = "authenticationKey=";
	std::string authenticationKey = extract(td->getTextVar("msgVFA"), delEnd, delBeg).c_str();

	if (authenticationKey == "")
		return FAILURE;
	else{
		td->setTextVar("authenticationKey", authenticationKey);
		return SUCCESS;
	}



}

