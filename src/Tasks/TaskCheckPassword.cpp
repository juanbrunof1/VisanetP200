// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskCheckPassword.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../Utils/Converter.h"
#include "../Thread/Thread.h"
#include "../UI/InputView.h"
#include <sysinfo/sysinfo.h>

#define PASSWORD_LEN 5

TaskCheckPassword::~TaskCheckPassword() {}

TaskCheckPassword::TASK_RESULT TaskCheckPassword::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table = NULL;
	TASK_RESULT result = SUCCESS;

	int ret_val = -1;  // PGC BACKLIGHT 10Nov21

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21

//	if(table->moveNext() != core::Table::SUCCESS){
//		td->setTextVar("C02_RESPONSE",Converter::DecimalToHex(Converter::HexToBit("00").to_ulong()));
//		context->getDictionary()->setToken("core_task_failed","CONTRASENNA NO ASIGNADA AL ADMINISTRADOR");
//		delete table;
//		return FAILURE;
//	}

	this->password = td->getTextVar("CF1_ADMIN_PWD");
	LOGF_TRACE("PASSWORD SIZE %d", this->password.size());
	this->passwordPrompt = "ENTRE PASSWORD";

	if( (result = verifyPassword(context->getCurrentWorkflowName()) ) == EXIT){
		td->setTextVar("C02_RESPONSE",Converter::DecimalToHex(Converter::HexToBit("00").to_ulong()));
		context->getDictionary()->setToken("core_task_failed","CONTRASENNA INCORRECTA");
		return FAILURE;
	}

	return result;
}


TaskCheckPassword::TASK_RESULT TaskCheckPassword::verifyPassword(std::string viewTitle) {
	TASK_RESULT result = SUCCESS;
	InputView passView;

	passView.setHeaderTitle(viewTitle);
	passView.setBodyTitle(this->passwordPrompt);
	passView.setInputType(InputView::PASSWORD);
	//passView.setInputMaxLen(this->password.size());
	passView.setInputMaxLen(PASSWORD_LEN);
	passView.setAllowedChars("0123456789");


	switch (passView.show()) {
		case BaseView::OK:
			LOGF_TRACE("%s == %s", passView.getVarValue("input_field").c_str() , this->password.c_str());
			result = (passView.getVarValue("input_field") == this->password) ? SUCCESS : EXIT;
			break;
		case BaseView::CANCEL:
			result = CANCEL;
			break;
		case BaseView::TIMEOUT:
			result = TIMEOUT;
			break;
		case BaseView::ERROR:
			result = FAILURE;
			break;
	}
	return result;
}
