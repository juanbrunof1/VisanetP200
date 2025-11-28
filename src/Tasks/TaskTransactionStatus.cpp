// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskTransactionStatus.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../UI/TestView.h"
#include "../Utils/Converter.h"
#include "../UI/AlertView.h"

#include "../Thread/Thread.h"

TaskTransactionStatus::~TaskTransactionStatus() {}

TaskTransactionStatus::TASK_RESULT TaskTransactionStatus::execute(core::Context *context) {
	TASK_RESULT result = SUCCESS;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	AlertView alertView;


	if(td->entryMode == td->ENTRY_MODE_CHIP)
	{
		if(!context->getEmvManager()->isCardInserted()){
			 context->getEmvManager()->stopTransaction();
			 context->getDictionary()->setToken("core_task_failed","SE RETIRO TARJETA ANTES DE TIEMPO");
			 td->setIntVar("IE1_RESPONSE_P4",0x05);
			 return FAILURE;
		}
		else{

		// ENV https://tvr-decoder.appspot.com/ value - 00000000000000005E031F03
		//
				td->setIntVar("IE1_RESPONSE_P4",0x00);

				/*
				core::EMVManager::EMV_RESULT emvResult = context->getEmvManager()->continueOffline(td->baseAmount, td->getTextVar("CFO_REQUEST_P1"), 2);

				std::string emvCrypto = td->getTextVar("IE1_REQUEST_P5") == "00" ? "40" : "00";

				switch(emvResult){

					case core::EMVManager::APPROVED_OFFLINE:
						emvCrypto = (emvCrypto == "00") ? emvCrypto : "40";
						break;

					case core::EMVManager::DECLINED:
						emvCrypto = (emvCrypto == "00") ? emvCrypto : "00";
						break;
					case core::EMVManager::GO_ONLINE:
						emvCrypto = (emvCrypto == "00") ? emvCrypto : "40";
						break;
					case core::EMVManager::FALLBACK:
					case core::EMVManager::CANCEL:
					case core::EMVManager::TIMEOUT:
					case core::EMVManager::FAILURE:
					case core::EMVManager::PINBYPASS:
						emvCrypto = (emvCrypto == "00") ? emvCrypto : "FF";
						break;
				}

				*/


				td->setTextVar("IE1_RESPONSE_P5", td->getTextVar("EndCryptogram"));

				td->setTextVar("IE1_RESPONSE_P6",context->getEmvManager()->getTag(0x9F26, true));

				td->setTextVar("IE1_RESPONSE_P7",context->getEmvManager()->getTag(0x95, true));

				std::string EMVCVMList = context->getEmvManager()->getTag(0x8E, true);
				bool isSignatureEnable = false;
				if(EMVCVMList.length() > 8){
					std::string EMVCVMListCodes = EMVCVMList.substr(8, EMVCVMList.length() - 8);
					for(std::size_t i = 0; i < EMVCVMListCodes.length(); i+=2){
						if(EMVCVMListCodes[i] == '^'){
							isSignatureEnable = true;
							i = EMVCVMListCodes.length();
						}
					}
				}
				td->setTextVar("IE1_RESPONSE_P8", isSignatureEnable ? Converter::DecimalToHex(Converter::HexToBit("00").to_ulong()):Converter::DecimalToHex(Converter::HexToBit("01").to_ulong()) );  // Sin Firma

				td->setTextVar("IE1_RESPONSE_P9", std::string(32, char(0)));

				core::WaitView view;
				view.setHeaderTitle("VISANET");
				view.setBodyTitle("ENVIANDO RESPUESTA AL SERVIDOR...");
				view.show();
		}
	}
	return result;
}
