// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskEMV_ContinueOffline.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../Utils/Converter.h"
#include "../UI/AlertView.h"

TaskEMV_ContinueOffline::~TaskEMV_ContinueOffline() {}


/**
 * Performs various EMV steps: DATA AUTHENTICATION / CARDHOLDER VERIFICATION / RESTRICTIONS PROCESSING / TERMINAL RISK MGMT /
 * TERMINAL ACTION ANALYSIS / ON/OFFLINE DECISION
 * @param context
 * @return
 */
TaskEMV_ContinueOffline::TASK_RESULT TaskEMV_ContinueOffline::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
		TASK_RESULT result = SUCCESS;
		core::EMVManager:: EMV_RESULT emvResult;
		bool isDemoMode = dbHelpers::isDemoMode(context->getParamsDB());
		core::Table *table=NULL;
		char sqlQuery[200];
		std::string formattedAmount;
		std::string auxAmount;
		char temp[50];
		AlertView alertView;
		std::string tag95;
		int bit;

		if((td->entryMode!=td->ENTRY_MODE_CHIP)) return(SUCCESS);

//		LOGF_TRACE("MONTO = %s", td->baseAmount.c_str());
//		formattedAmount = core::utils::formatAmount(table->getCurrentRow()->getFieldValue("symbol"), "1000000");

		long double amount =  Converter::StrToLongInt(td->baseAmount.c_str());
		long double tip = Converter::StrToLongInt(td->getTextVar("CMD_PrompMessage4").c_str());			// Es cashback en la pr�ctica!!!!

		std::string baseAmount = Converter::formatToThousands(amount + tip,',','.');


		// Added by Bruno Fuentes 23NOV19
		std::string currCode = td->getTextVar("CMD_PrompMessage13").c_str();
		if (currCode.length() <= 0) {			
			// Load Currency Symbol from DataBase
			currCode = td->getTextVar("CFO_REQUEST_P2");
		}
		// Added by Bruno Fuentes 23NOV19
		LOGF_TRACE("Line %d, ***DATO SIMBOLO MONEDA: %s**********************", __LINE__, currCode.c_str());			
		
		std::string messageBoby = "MONTO : " + currCode + " " + baseAmount;


		context->getEmvManager()->setPinParams(	1,
												"EnterPin.html",
												10000,
												4,
												12,
												"VISANET",
												context->getDictionary()->getToken("core_enter_pin"),
												context->getDictionary()->getToken("core_wrong_pin"),
												context->getDictionary()->getToken("core_wrong_pin_last_retry"),
												td->card_pan
											  );


		sprintf(sqlQuery, "select * from CURRENCIES where recid=%d", 1);
		if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) return FAILURE;
		if(table->moveNext()!=core::Table::SUCCESS) return FAILURE;

		emvResult = context->getEmvManager()->continueOffline(	td->baseAmount,
																td->getTextVar("CMD_PrompMessage4"),
																table->getCurrentRow()->getFieldValue("code"),
																atoi(table->getCurrentRow()->getFieldValue("precision").c_str()));

		LOGF_TRACE("TAG 8A = %s", context->getEmvManager()->getTag(0x8A, false).c_str());
		LOGF_TRACE("TAG 9F1B = %s", context->getEmvManager()->getTag(0x9F1B, false).c_str());
		LOGF_TRACE("TAG 95 = %s", context->getEmvManager()->getTag(0x95, false).c_str());
		LOGF_TRACE("TAG 5F24 = %s", context->getEmvManager()->getTag(0x5F24, false).c_str());
		LOGF_TRACE("TAG 9F1D (risk) = %s", context->getEmvManager()->getTag(0x9f1d, false).c_str());
		LOGF_TRACE("TAG 9F33 (term caps) = %s", context->getEmvManager()->getTag(0x9f33, false).c_str());
		LOGF_TRACE("TAG 9F34 (cvm result) = %s", context->getEmvManager()->getTag(0x9f34, false).c_str());
		LOGF_TRACE("TAG 9F03 = %s", context->getEmvManager()->getTag(0x9F03, false).c_str());

		strcpy(td->card_track2, context->getEmvManager()->getTrack2().c_str());

		LOGF_TRACE("TAG 9B (TSI) = %s", context->getEmvManager()->getTag(0x9B, false).c_str());
		td->setTextVar("TSI",context->getEmvManager()->getTag(0x9B, true));
		
		// jbf 20210327
		LOGF_TRACE("TAG 84 = %s", context->getEmvManager()->getTag(0x84, false).c_str());

		switch(emvResult)	{
			case core::EMVManager::GO_ONLINE:
				td->emvTrxStatus = td->TRX_STATUS_GO_ONLINE;
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>GO_ONLINE");

				td->setIntVar("codeStatus",0x00);
				LOGF_TRACE("IAC = %s", context->getEmvManager()->getTag(0x9F0F, true).c_str());
				td->setTextVar("IAC", context->getEmvManager()->getTag(0x9F0F, true).c_str());

				tag95 = context->getEmvManager()->getTag(0x95, true);
				bit = Converter::bitTLV( tag95, 2, 5);
				if ( bit==1 ) {
					context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("core_emv_denied"));
					//core::Error::setDescription(context->getDictionary()->getToken("core_iso8583_resp_code_38"));
					core::Error::setDescription("PIN BLOQUEADO");
					result =  FAILURE;
				}
				else {
					if(context->getEmvManager()->getEncryptedPinBlock().size()) td->setTextVar("F52", context->getEmvManager()->getEncryptedPinBlock());
					result =  SUCCESS;
				}
				break;

			case core::EMVManager::APPROVED_OFFLINE:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>APPROVED_OFFLINE");
				td->emvTrxStatus = td->TRX_STATUS_APPROVED_OFFLINE;
				td->setIntVar("codeStatus",0x00);
				td->setTextVar("F38", "Y1");
				LOGF_TRACE("TAG 95 = %s", context->getEmvManager()->getTag(0x95, false).c_str());
				switch(td->trxType) {
					case TransactionData::TRX_TYPE_SALE:
						td->trxType = TransactionData::TRX_TYPE_SALE_OFFLINE;
						break;
					//TODO: Implement other cases as needed
				}
				result =  SUCCESS;
				break;

			case core::EMVManager::CANCEL:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>CANCEL");
				td->setIntVar("codeStatus",0x03);
				result =  CANCEL;
				break;

			case core::EMVManager::TIMEOUT:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>TIMEOUT");
				td->setIntVar("codeStatus",0x99);
				return TIMEOUT;

			case core::EMVManager::FALLBACK:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>FALLBACK");
				td->setIntVar("codeStatus",0x00);
				td->setIntVar("statusTransaction",1);
				core::Error::setDescription(context->getDictionary()->getToken("core_emv_declined"));
				break;
			case core::EMVManager::DECLINED:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>DECLINED");

				LOGF_TRACE("IAC = %s", context->getEmvManager()->getTag(0x9F0E, true).c_str());
				td->setTextVar("IAC", context->getEmvManager()->getTag(0x9F0E, true).c_str());
				td->setIntVar("codeStatus",0x00);
				context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("core_emv_declined"));

				tag95 = context->getEmvManager()->getTag(0x95, true);
				bit = Converter::bitTLV( tag95, 2, 5);
				if ( bit==1 ) {
					//context->getDictionary()->setToken("core_task_failed","PIN BLOQUEADO");
					core::Error::setDescription("PIN BLOQUEADO");
					//core::Error::setDescription(context->getDictionary()->getToken("core_iso8583_resp_code_38"));
				}
				result =  FAILURE;
				break;
			case core::EMVManager::FAILURE:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>FAILURE");
				td->setIntVar("codeStatus",0x03);
				result =  CANCEL;
				break;
		}

		return result;
}
