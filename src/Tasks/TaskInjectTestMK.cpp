// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskInjectTestMK.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskInjectTestMK::~TaskInjectTestMK() {}

TaskInjectTestMK::TASK_RESULT TaskInjectTestMK::execute(core::Context *context) {
	unsigned char buffer1[500];
	size_t len1;
	int result;

	result = context->getSecManager()->resetKeys();
	LOGF_TRACE("--TaskInjectTestMK-- resetKeys = %d", result);
	result = context->getSecManager()->selectHost(1);
	LOGF_TRACE("--TaskInjectTestMK-- selectHost = [%d]", result);
	core::utils::convertASCII2Hex("88888888888888888888888888888888", buffer1, &len1);
	LOGF_TRACE("--TaskInjectTestMK-- MasterKey = [%s]", "88888888888888888888888888888888");
	result = context->getSecManager()->loadMasterKey(0x00, 0, buffer1, len1);
	LOGF_TRACE("--TaskInjectTestMK-- loadMasterKey = [%d]", result);

	return SUCCESS;
}
