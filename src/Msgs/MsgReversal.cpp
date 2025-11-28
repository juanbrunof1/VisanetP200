// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "MsgReversal.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

MsgReversal::ISO8583_RESULT MsgReversal::load(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	unsigned char MAC[8];
	unsigned char *packedMsg;
	size_t msgSize;

	this->setFieldValue(core::MSGTYPE, "0400");
	this->setFieldValue(core::B64_MAC, "0000000000000000");		// Dummy. El MAC se calcula abajo.
	return SUCCESS;
}



MsgReversal::ISO8583_RESULT MsgReversal::unload(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	return SUCCESS;
}

