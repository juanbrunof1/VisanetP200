// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "VFASignature.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

VFASignature::VFA_RESULT VFASignature::formatMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	std::string msgSignature;

	msgSignature = td->getTextVar("request")
						+ "solutionType=" + "12"
						+ "&authenticationKey=" + td->getTextVar("authenticationKey")
						+ "&terminalId="+ td->terminalID
						+ "&signature=" +  td->getTextVar("signatureFile")
						+ "&signatureFormat=" + td->getTextVar("signature")
						+ "&version=PWMobile-2.0"
						+ " HTTP/1.1\r\nHost: " + td->getTextVar("priIP")
						+ "\r\nContent-Type: application/json\r\nCache-Control: no-cache\r\n\r\n";


	td->setTextVar("msgVFASignature", msgSignature.c_str());
	printf("msgVFASignature2 %s" , td->getTextVar("msgVFASignature").c_str());

	return SUCCESS;

}


std::string extractSignature(const std::string& str, std::string beg, std::string end)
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


VFASignature::VFA_RESULT VFASignature::parseMsg(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	LOGF_TRACE("MSGVFA : %s" , td->getTextVar("msgVFASignature").c_str());

	/*std::string delBeg = "&";
	std::string delEnd = "&authCode=";
	std::string authCode = extractSale(td->getTextVar("msgVFASale"), delEnd, delBeg).c_str();
	td->setTextVar("authCode", authCode.c_str());*/
	//if (transactionStatus == "CD")
		//return FAILURE;
	//else{
		return SUCCESS;
	//}
}





