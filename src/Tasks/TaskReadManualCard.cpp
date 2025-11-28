// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskReadManualCard.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../DBHelpers.h"
#include "../Utils/Converter.h"

#include <UI/BaseView.h>
#include "../UI/InputView.h"
#include "../Utils/Led.h"
#include <sysinfo/sysinfo.h>

TaskReadManualCard::~TaskReadManualCard() {}

TaskReadManualCard::TASK_RESULT TaskReadManualCard::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	InputView view;
	TASK_RESULT result=FAILURE;
	unsigned char lenCVV;
	int ret_val = -1;  // PGC BACKLIGHT 10Nov21

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21

	core::Table *table=NULL;

	if(td->entryMode!=td->ENTRY_MODE_MANUAL) return(SUCCESS);

	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(context->getDictionary()->getToken("enter_pan"));
	view.setBodyMessage(" ");
	view.setInputType(InputView::TEXT);
	view.setInputText(td->getTextVar("keyPressed"));
	view.setInputMaxLen(19);
	view.setAllowedChars("0123456789");

	int tout = 0;
	LOGF_TRACE("TOUT de Enter Data: %s === %d", td->getTextVar("CFO_REQUEST_P7").c_str(),(int)td->getTextVar("CFO_REQUEST_P7").c_str()[0]);
	tout = (int)td->getTextVar("CFO_REQUEST_P7").c_str()[0];

	view.setInputTimeOut((unsigned char)tout);

	Led::Off();
	while(1) {
		switch(view.show()) {
			case core::BaseView::CANCEL:
				td->setIntVar("codeStatus",0x03);
				result = CANCEL;
				goto End;
			case core::BaseView::TIMEOUT:
				td->setIntVar("codeStatus",0x99);
				result = TIMEOUT;
				goto End;
			case core::BaseView::ERROR:
				td->setIntVar("codeStatus",0x00);
				result = FAILURE;
				goto End;
		}

		//if(view.getVarValue("inputfield").size()<13) continue;
		break;
	}

	strcpy(td->card_pan, view.getVarValue("input_field").c_str());
	td->setTextVar("nroCard",td->card_pan);

	result = SUCCESS;
	td->setIntVar("codeStatus",0x00);
End:
	if(table) delete table;

	return result;
}
