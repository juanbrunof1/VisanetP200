// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskPresentRawCard.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../UI/PresentCardView.h"
#include "../Thread/Thread.h"
#include "../Utils/Converter.h"
#include "../Utils/Led.h"

TaskPresentRawCard::~TaskPresentRawCard() {}

TaskPresentRawCard::TASK_RESULT TaskPresentRawCard::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	this->context = context;
	TASK_RESULT result = FAILURE;
	int mask = 0;
	PresentCardView view;
	WaitView waitView;
	unsigned char tec;
	unsigned char data[300];
	unsigned short dataLen=0;
	int waitSelectionResult;

	waitView.setHeaderTitle("VENTA");
	view.setHeaderTitle("VENTA");

	// Add Default Scheme List
	view.addSchemes("Visanet");
	view.addSchemes("Visa_debit");


	if(MSR_DataAvailable()==1) {
		MSR_Deactivate();
	}


	view.supportMSR(true);
	view.supportEMVCt(false);
	view.supportEMVCtls(false);
	mask = CTS_MSR;
	view.setBodyMessage(td->getTextVar("CMD_PrompMessage1"));
	if(this->startTecSelection(mask)!=SUCCESS) goto End;

	view.setTimeOut(td->timer.remainingMilliSeconds);
	view.show(&this->uiResult, &TaskPresentRawCard::uiAsyncCall_CB);

	this->uiResult = 0;

	while(1) {
		LOGF_TRACE("Waiting...");
		switch(this->uiResult) {
			case core::BaseView::CANCEL:
				td->setIntVar("codeStatus", 0x03);
				result = CANCEL;
				td->entryMode = td->ENTRY_MODE_UNDEF;
				view.abort();
				goto End;
			case core::BaseView::TIMEOUT:
				td->setIntVar("codeStatus", 0x99);
				result = TIMEOUT;
				td->entryMode = td->ENTRY_MODE_UNDEF;
				view.abort();
				goto End;
		}

		waitSelectionResult = cts_WaitSelection(&tec, data, &dataLen, 50);
		LOGF_TRACE("waitSelectionResult = %d", waitSelectionResult);
		LOGF_TRACE("dataLen = %d", dataLen);
		if(waitSelectionResult==CTS_OK) break;

		switch(waitSelectionResult) {
			case CTS_IN_PROGRESS:
				continue;
			case CTS_TIMEOUT:
				td->setIntVar("codeStatus", 0x99);
				result = TIMEOUT;
				view.abort();
				goto End;
			default:
				td->setIntVar("codeStatus", 0x01);
				context->getDictionary()->setToken("core_task_failed","ERROR DE LECTURA DE CHIP");
				result = FAILURE;
				view.abort();
				goto End;
		}
	} //end while(1)

	td->setIntVar("codeStatus",0x00);
	result = SUCCESS;
	view.abort();

	if(tec==CTS_MSR) {
		td->entryMode = td->ENTRY_MODE_MSR;
		waitView.setBodyTitle("PROCESANDO...");
		waitView.show();
	}

End:
	cts_StopSelection();
	return result;

}

TaskPresentRawCard::TASK_RESULT TaskPresentRawCard::startTecSelection(int mask) {
	int result;
	unsigned char options[10];

	core::Table *table=NULL;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

	memset(options, 0, sizeof(options));
	options[6] = CTS_PURE_CARD_DETECTION;
	options[8]= 0xff;							//TIMEOUT lectura MSR, exclusivo UX
	options[9]= 0xff;

	//LOGF_TRACE("TOUT de Enter Data: %s === %d", td->getTextVar("CFO_REQUEST_P6").c_str(),(int)td->getTextVar("CFO_REQUEST_P6").c_str()[0]);
	int tout = (int)td->getTextVar("CFO_REQUEST_P6").c_str()[0];
	//LOGF_TRACE("startTecSelection.tout = %d", tout);
	result = cts_StartSelection(mask, tout, NULL, NULL, options, sizeof(options));
	//LOGF_TRACE("startTecSelection.cts_StartSelection.result = %d", result);
	if(result!=CTS_OK) return FAILURE;

	return SUCCESS;

}

void TaskPresentRawCard::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) {
	int *result = (int*) data;
	*result = uidata.result();
}
