/*
 * TaskEMVTags.cpp
 *
 *  Created on: 10/4/2017
 *      Author: GabrielaT1
 */

// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskEMVTags.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"

TaskEMVTags::~TaskEMVTags() {}

TaskEMVTags::TASK_RESULT TaskEMVTags::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result;
	core::EMVManager:: EMV_RESULT emvResult;
	std::string EMVTags;
	bool isDemoMode = dbHelpers::isDemoMode(context->getParamsDB());

	if(isDemoMode) return(SUCCESS);

	if(td->entryMode!=td->ENTRY_MODE_CHIP) return(SUCCESS);

	//jbf tempo LOGF_TRACE("cardResponse.T_5F34_PANSequenceNo= %s", context->getEmvManager()->getTag(0x5F34, false));

	EMVTags += context->getEmvManager()->getTag(0x9F26, false);
	EMVTags += context->getEmvManager()->getTag(0x9F27, false);
	EMVTags += context->getEmvManager()->getTag(0x9F10, false);
	EMVTags += context->getEmvManager()->getTag(0x9F37, false);
	EMVTags += context->getEmvManager()->getTag(0x9F36, false);
	EMVTags += context->getEmvManager()->getTag(0x95, false);
	EMVTags += context->getEmvManager()->getTag(0x9A, false);
	EMVTags += context->getEmvManager()->getTag(0x9C, false);
	EMVTags += context->getEmvManager()->getTag(0x9F02, false);
	EMVTags += context->getEmvManager()->getTag(0x5F2A, false);
	EMVTags += context->getEmvManager()->getTag(0x82, false);
	EMVTags += context->getEmvManager()->getTag(0x9F1A, false);
	EMVTags += context->getEmvManager()->getTag(0x9F34, false);
	EMVTags += context->getEmvManager()->getTag(0x9F33, false);
	EMVTags += context->getEmvManager()->getTag(0x9F35, false);
	EMVTags += context->getEmvManager()->getTag(0x9F1E, false);
	EMVTags += context->getEmvManager()->getTag(0x9F53, false);
	EMVTags += context->getEmvManager()->getTag(0x84, false);
	EMVTags += context->getEmvManager()->getTag(0x9F09, false);
	EMVTags += context->getEmvManager()->getTag(0x9F41, false);
	EMVTags += context->getEmvManager()->getTag(0x9F03, false);
	EMVTags += context->getEmvManager()->getTag(0x5F34, false);
	EMVTags += context->getEmvManager()->getTag(0x9F33, false);
	EMVTags += context->getEmvManager()->getTag(0x5F20, false);
	EMVTags += context->getEmvManager()->getTag(0x57, false);

	LOGF_TRACE("EMVTags = %s", EMVTags.c_str());
	td->setTextVar("EMVTags", EMVTags);


	return SUCCESS;
}
