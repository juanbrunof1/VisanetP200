// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "MsgSale.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

MsgSale::ISO8583_RESULT MsgSale::load(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);
	char temp[50];

	enableReversal();

	if(td->entryMode==td->ENTRY_MODE_MANUAL || this->isBatchUpload) {
		this->setFieldValue(core::B2_PAN, td->card_pan);
		this->setFieldValue(core::B14_EXPD, td->card_exp_date);
	}
	else if(td->entryMode==td->ENTRY_MODE_MSR) {
		this->setFieldValue(core::B35_TRK2, td->card_track2);
	}
	else if(td->entryMode==td->ENTRY_MODE_CHIP) {
		this->setFieldValue(core::B35_TRK2, td->card_track2);
		this->setFieldValue(core::B55_ICC, td->getTextVar("F55"));
	}

	if(!td->getTextVar("F52").empty()) {
		this->setFieldValue(core::B52_PIN, 	td->getTextVar("F52"));
	}

	if(td->CVV2.size()) {
		if(td->isAmex) {
			this->setFieldValue(core::B53_SCI, td->CVV2);
		}
		else {
			this->setFieldDef(core::B55_ICC, core::ISO8583FieldDef(core::B55_ICC, core::LLLVAR_ANS, 999));
			this->setFieldValue(core::B55_ICC, td->CVV2);
		}
	}

	if(this->isBatchUpload) {
		this->setFieldValue(core::MSGTYPE,  "0320");
		this->setFieldValue(core::B37_RRN, td->getTextVar("F37"));
		sprintf(temp, "0200%06d%s", atoi(td->getTextVar("F11_orig").c_str()), td->getTextVar("F37").c_str());
		this->setFieldValue(core::B60_PRIVATE, temp);
	}
	else {
		this->setFieldValue(core::MSGTYPE,  "0200");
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
	this->setFieldValue(core::B41_TID,  td->terminalID);
	this->setFieldValue(core::B42_ACCID, td->merchantNumber);
	this->setFieldValue(core::B49_CURR, td->getTextVar("F49"));
	this->setFieldValue(core::B64_MAC, "0000000000000000");		// Dummy. El MAC por fuera
	return SUCCESS;
}

MsgSale::ISO8583_RESULT MsgSale::unload(void* transactionData) {
	TransactionData* td = static_cast<TransactionData*>(transactionData);

	td->setTextVar("F37", this->getFieldValue(core::B37_RRN));
	td->setTextVar("F38" ,this->getFieldValue(core::B38_AUTH));
	td->setTextVar("F39" ,this->getFieldValue(core::B39_RESP_CODE));
	td->setTextVar("F55", this->getFieldValue(core::B55_ICC));

	return SUCCESS;
}

