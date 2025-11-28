// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskCheckExpDate.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/AlertViewTimeOut.h"
#include "../VSApplication.h"
#include <sysinfo/sysbeep.h>
#include <sysinfo/sysinfo.h>

TaskCheckExpDate::~TaskCheckExpDate() {}

TaskCheckExpDate::TASK_RESULT TaskCheckExpDate::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table=NULL;
	char sqlQuery[200];
	TASK_RESULT result=FAILURE;
	std::string currDate;
	char expDate[8+1];
	char temp[2+1];
	int lastDay;
	int year;
	int month;
	AlertViewTimeOut alertView;
	alertView.setHeaderTitle("VISANET");
	alertView.setHideButtons();
	alertView.setTimeOut(1);
	alertView.setBodyTitle("FECHA INVALIDA");

	int ret_val = -1;  // PGC BACKLIGHT 10Nov21

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21

	if(td->entryMode!=td->ENTRY_MODE_MANUAL) return(SUCCESS);

	if(strlen(td->card_exp_date) != 4) {
		this->setJumpToTask("AskExpDate");
		alertView.show(AlertViewTimeOut::TYPE_ERROR);
		vfisysinfo::sysBeepError(VSApplication::instance()->getBeepVolume());
		return SUCCESS;
	}

	currDate = core::utils::getDate("YYYYMMDD");

	memset(temp, 0, sizeof(temp));
	memcpy(temp, &td->card_exp_date[0], 2);
	year = 2000 + atoi(temp);

	memset(temp, 0, sizeof(temp));
	memcpy(temp, &td->card_exp_date[2], 2);
	month = atoi(temp);

	lastDay = core::utils::getLastDayOfMonth(month, year);
	sprintf(expDate, "%04d%02d%02d", year, month, lastDay);

	if(month > 12){
		this->setJumpToTask("AskExpDate");
		alertView.show(AlertViewTimeOut::TYPE_ERROR);
		vfisysinfo::sysBeepError(VSApplication::instance()->getBeepVolume());
		return SUCCESS;
	}

	if(strcmp(currDate.c_str(), expDate)>0) {
		td->setIntVar("codeStatus",0x99);
		context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("err_expired_card"));
		return FAILURE;
	}

	result = SUCCESS;

	return result;


}
