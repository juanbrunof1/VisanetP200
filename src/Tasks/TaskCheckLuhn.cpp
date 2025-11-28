// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskCheckLuhn.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include <sysinfo/sysinfo.h>


TaskCheckLuhn::~TaskCheckLuhn() {}

TaskCheckLuhn::TASK_RESULT TaskCheckLuhn::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table=NULL;
	char sqlQuery[200];
	TASK_RESULT result = FAILURE;
	int ret_val = -1;  // PGC BACKLIGHT 10Nov21

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("MONTO CTS_CHIP = %s", td->baseAmount.c_str());
	
	if(td->entryMode == TransactionData::ENTRY_MODE_CTLS) return SUCCESS;

	if(td->configOptions[3]){				// Bit 3: Validar Numero De Cuenta
		if(core::utils::checkLuhn(td->card_pan)==false) {
			result = FAILURE;
			context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("err_invalid_card"));
			goto End;
		}
	}
	result = SUCCESS;

End:
	if(table) delete table;
	td->setIntVar("codeStatus", result == SUCCESS ? 0x00 : 0x09);
	return result;


}
