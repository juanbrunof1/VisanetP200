// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "MsgCommTest.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

MsgCommTest::ISO8583_RESULT MsgCommTest::load(core::Context* context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	ISO8583_RESULT result = FAILURE;
	char sqlQuery[200];
	core::Table *t;

	sprintf(sqlQuery, "select * from ISO8583 where recID = %d", td->recID_ISO8583);

	if(context->getParamsDB()->executeSQL(sqlQuery, &t)!=core::Database::SUCCESS) goto End;
	if(t->moveNext()!=core::Table::SUCCESS) goto End;

	this->setTPDU(t->getCurrentRow()->getFieldValue("tpdu"));

	this->setFieldValue(core::MSGTYPE,  "0800");
	this->setFieldValue(core::B2_PAN,   td->card_pan);
	this->setFieldValue(core::B3_PROC,  "990000");
	this->setFieldValue(core::B4_TOTAM, td->baseAmount);
	this->setFieldValue(core::B11_STAN, "000123");
	this->setFieldValue(core::B22_POSE, "022");
	this->setFieldValue(core::B24_NII,  t->getCurrentRow()->getFieldValue("nii"));
	this->setFieldValue(core::B25_POCC, "00");
	this->setFieldValue(core::B41_TID,  t->getCurrentRow()->getFieldValue("terminalId"));
	this->setFieldValue(core::B42_ACCID,t->getCurrentRow()->getFieldValue("merchantNumber"));

	result = SUCCESS;

End:
	delete t;
	return result;
}



MsgCommTest::ISO8583_RESULT MsgCommTest::unload(core::Context* context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);


	return SUCCESS;
}

