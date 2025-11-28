// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskInjectMasterKey.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/MasterKeyWaitView.h"
#include "../Utils/Converter.h"
#include "../Thread/Thread.h"

TaskInjectMasterKey::~TaskInjectMasterKey() {}

TaskInjectMasterKey::TASK_RESULT TaskInjectMasterKey::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	MasterKeyWaitView waitView;
	waitView.setBodyTitle(context->getCurrentWorkflowName());
	int result;


	result = context->getSecManager()->resetKeys();
	LOGF_TRACE("resetKeys = %d", result);
	waitView.setBodyMessage("RESETEANDO LLAVE");
	waitView.show();
	sleep(2);

	std::string data =  td->getTextVar("C02_REQUEST");
	size_t len = data.size();
	unsigned char buffer[500];
	memcmp(buffer, data.c_str(), len);
	//core::utils::convertASCII2Hex("d7b1092b819f7e597d6a819a06f3b4f0", buffer, &len);
	waitView.setBodyMessage("PROCESANDO LLAVE");
	waitView.show();
	sleep(2);

	result = context->getSecManager()->loadMasterKey(0x00, 0, buffer, len);
	LOGF_TRACE("loadMasterKey = %d", result);
	waitView.setBodyMessage("ACTUALIZANDO LLAVE");
	waitView.show();
	sleep(2);

	td->setTextVar("C02_RESPONSE",Converter::DecimalToHex(Converter::HexToBit("01").to_ulong()));
	return SUCCESS;
}



