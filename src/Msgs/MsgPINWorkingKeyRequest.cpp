// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "MsgPINWorkingKeyRequest.h"

MsgPINWorkingKeyRequest::ISO8583_RESULT MsgPINWorkingKeyRequest::load(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	ISO8583_RESULT result = FAILURE;
	char sqlQuery[200];
	core::Table *t;

	disableReversal();

	this->setTPDU(td->getTextVar("TPDU"));

	this->setFieldValue(core::MSGTYPE,  "0800");
	this->setFieldValue(core::B3_PROC,  "921000");
	this->setFieldValue(core::B11_STAN, td->traceNumber);
	this->setFieldValue(core::B24_NII,  td->getTextVar("F24"));
	this->setFieldValue(core::B41_TID,  td->terminalID);
	this->setFieldValue(core::B42_ACCID, td->merchantNumber);
	this->setFieldValue(core::B62_PRIVATE, "0000000000000000");

	return SUCCESS;
}

MsgPINWorkingKeyRequest::ISO8583_RESULT MsgPINWorkingKeyRequest::unload(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	td->setTextVar("F39", this->getFieldValue(core::B39_RESP_CODE));
	td->setTextVar("F62", this->getFieldValue(core::B62_PRIVATE));
	return SUCCESS;
}

