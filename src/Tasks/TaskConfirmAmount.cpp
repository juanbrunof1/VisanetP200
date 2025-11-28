// precompiled header
#include "../pch.h"
#include <Application/Task.h>
#include <Application/Error.h>

#include <log/liblog.h>
#include <sstream>
#include <cstdlib>
#include <cmath>

// related header --------------------------------------------------------------------------------------
#include "TaskConfirmAmount.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../Utils/Converter.h"
#include "../UI/YesNoCancelMultiMessageView.h"
#include "../UI/AlertViewTimeOut.h"

TaskConfirmAmount::TaskConfirmAmount(): core::Task("TaskConfirmAmount"){
}

TaskConfirmAmount::~TaskConfirmAmount() {
}

TaskConfirmAmount::TASK_RESULT TaskConfirmAmount::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= SUCCESS;
	YesNoCancelMultiMessageView yesnocancelView;
	WaitView waitView;

	bool ES_CONFI_AMOUN = td->getTextVar("CF1_ES_CONFI_AMOUN") == "1";

	if(ES_CONFI_AMOUN) {

		long double amount =  Converter::StrToLongInt(td->baseAmount.c_str());
		long double tip = Converter::StrToLongInt(td->getTextVar("CMD_PrompMessage4").c_str());
		long double formatAmount = amount / 100.0;
		std::string baseAmount = Converter::formatToThousands(amount + tip,',','.');
		
		// Added by Bruno Fuentes 23NOV19
		std::string currCode = td->getTextVar("CMD_PrompMessage13").c_str();
		if (currCode.length() <= 0) {			
			// Load Currency Symbol from DataBase
			currCode = td->getTextVar("CFO_REQUEST_P2").c_str();
		}
		// Added by Bruno Fuentes 23NOV19
		LOGF_TRACE("Line %d, ***DATO SIMBOLO MONEDA: %s**********************", __LINE__, currCode.c_str());	
		
		if(atoi(td->baseAmount.c_str()) <= 0) {
			core::Error::setCode("err_invalid_amount");
			result = FAILURE;
		}

		std::string yesnocancelBodyMessage = context->getDictionary()->getToken("confirm_sale_amount") + ": "	+
							currCode + " " + baseAmount;

		yesnocancelView.setHeaderTitle(context->getDictionary()->getToken("confirm_title") );
		yesnocancelView.setBodyTitle(yesnocancelBodyMessage);
		yesnocancelView.setTimeOut(td->timer.remainingMilliSeconds);

		switch(yesnocancelView.show()) {
			case core::BaseView::CANCEL:
			case core::BaseView::NO:
					td->setIntVar("codeStatus", 0x03);
					result = CANCEL;
					break;
			case core::BaseView::TIMEOUT:
					td->setIntVar("codeStatus", 0x99);
					result = TIMEOUT;
					break;
			case core::BaseView::YES:
					result = SUCCESS;
					break;
		}
	}

	if(result == SUCCESS){
		waitView.setHeaderTitle("VISANET");
		waitView.setBodyTitle("PROCESANDO...");
		waitView.show();
	}

	return result;

}
