// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskEMV_CompleteOnline.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../Utils/Utils.h"

TaskEMV_CompleteOnline::~TaskEMV_CompleteOnline() {}

TaskEMV_CompleteOnline::TASK_RESULT TaskEMV_CompleteOnline::execute(core::Context *context) {
		TransactionData* td = static_cast<TransactionData*>(context->transactionData);
		core::EMVManager:: EMV_RESULT emvResult;
		std::map<std::string, std::string> tags;
		std::string tag91;
		std::string script71;
		std::string script72;
		std::string buffer;
		std::string hostRespCode;
		std::string hostAuthCode;
		std::string emvCrypto;

		if(td->entryMode != td->ENTRY_MODE_CHIP) return(SUCCESS);

		buffer = td->getTextVar("IE1_REQUEST_P10");
		tags = Utils::getTagsFromTLV(buffer);

		tag91 = tags["91"];
		script71 = tags["71"];
		script72 = tags["72"];
		hostRespCode = td->getTextVar("IE1_REQUEST_P5");
		hostAuthCode = td->getTextVar("IE1_REQUEST_P6");

		LOGF_TRACE("TAG_91: %s",tag91.c_str());
		LOGF_TRACE("TAG_71: %s",script71.c_str());
		LOGF_TRACE("TAG_72: %s",script72.c_str());


		//F39 Respuesta del Host Status
		//F38 Código de Aprobación HEX

		emvResult = context->getEmvManager()->continueOnLine(hostRespCode, hostAuthCode, tag91, script71, script72);

		switch (emvResult) {
			case core::EMVManager::DECLINED:
				emvCrypto = "00";
				break;
			case core::EMVManager::SUCCESS:
				emvCrypto = "40";
				break;
		}

		td->setTextVar("EndCryptogram",emvCrypto);

		//td->setTextVar("TVR",context->getEmvManager()->getTag(0x95, true));
		//td->setTextVar("TSI",context->getEmvManager()->getTag(0x9B, true));
		//td->setTextVar("TC",context->getEmvManager()->getTag(0x9F26, true));

		return SUCCESS;
}
