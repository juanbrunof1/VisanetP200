// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "MsgCompletion.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

MsgCompletion::ISO8583_RESULT MsgCompletion::load(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	char temp[50];

	enableReversal();


	this->setFieldValue(core::B2_PAN, td->card_pan);
	this->setFieldValue(core::B14_EXPD, td->card_exp_date);

	if(this->isBatchUpload) {
		this->setFieldValue(core::MSGTYPE,  "0320");
		sprintf(temp, "0220%06d%s", atoi(td->getTextVar("F11_orig").c_str()), td->getTextVar("F37").c_str());
		this->setFieldValue(core::B60_PRIVATE, temp);
	}
	else {
		this->setFieldValue(core::MSGTYPE,  "0220");
	}

	this->setTPDU(td->getTextVar("TPDU"));
	sprintf(temp, "00%d000", td->accountType);
	this->setFieldValue(core::B3_PROC,  temp);
	this->setFieldValue(core::B4_TOTAM, td->baseAmount);
	//this->setFieldValue(core::B7_TIMESTAMP, core::utils::getDate("MMDD")+core::utils::getTime());
	this->setFieldValue(core::B11_STAN, td->traceNumber);
	this->setFieldValue(core::B12_TIME, td->trxTime);
	this->setFieldValue(core::B13_DATE, td->trxDate);
	this->setFieldValue(core::B22_POSE, td->calculatePosEntryMode());
	this->setFieldValue(core::B24_NII,  td->getTextVar("F24"));
	this->setFieldValue(core::B25_POCC, "00");
	this->setFieldValue(core::B37_RRN, td->getTextVar("F37"));
	this->setFieldValue(core::B38_AUTH, td->getTextVar("F38"));
	this->setFieldValue(core::B41_TID,  td->terminalID);
	this->setFieldValue(core::B42_ACCID, td->merchantNumber);
	this->setFieldValue(core::B49_CURR, td->getTextVar("F49"));
	this->setFieldValue(core::B64_MAC, "0000000000000000");		// Dummy. El MAC por fuera
	return SUCCESS;

	// TODO: llenar RRN y AUTH_CODE original
}

MsgCompletion::ISO8583_RESULT MsgCompletion::unload(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	td->setTextVar("F37", this->getFieldValue(core::B37_RRN));
	td->setTextVar("F38" ,this->getFieldValue(core::B38_AUTH));
	td->setTextVar("F39" ,this->getFieldValue(core::B39_RESP_CODE));

	return SUCCESS;
}

