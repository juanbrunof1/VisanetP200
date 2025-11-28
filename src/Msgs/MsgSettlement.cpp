// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "MsgSettlement.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

MsgSettlement::ISO8583_RESULT MsgSettlement::load(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	ISO8583_RESULT result = FAILURE;
	char temp[10];

	disableReversal();

	this->setTPDU(td->getTextVar("TPDU"));
	this->setFieldValue(core::MSGTYPE,  "0500");

	if(this->isBatchUpload)
		this->setFieldValue(core::B3_PROC,  "960000");
	else
		this->setFieldValue(core::B3_PROC,  "920000");

	this->setFieldValue(core::B11_STAN, td->traceNumber);
	this->setFieldValue(core::B12_TIME, core::utils::getTime());
	this->setFieldValue(core::B13_DATE, core::utils::getDate("MMDD"));
	this->setFieldValue(core::B24_NII,  td->getTextVar("F24"));
	this->setFieldValue(core::B41_TID,  td->terminalID);
	this->setFieldValue(core::B42_ACCID, td->merchantNumber);
	this->setFieldValue(core::B60_PRIVATE, td->getTextVar("F60"));
	this->setFieldValue(core::B63_PRIVATE, td->getTextVar("F63"));
	this->setFieldValue(core::B64_MAC, "0000000000000000");		// Dummy. El MAC se calcula abajo.

	return SUCCESS;
}



MsgSettlement::ISO8583_RESULT MsgSettlement::unload(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	td->setTextVar("F37", this->getFieldValue(core::B37_RRN));
	td->setTextVar("F39" ,this->getFieldValue(core::B39_RESP_CODE));

	return SUCCESS;
}

