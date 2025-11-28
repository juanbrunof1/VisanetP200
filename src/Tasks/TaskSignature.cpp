// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskSignature.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/SignatureView.h"
#include "../Thread/Thread.h"
#include "../UI/AlertViewTimeOut.h"

TaskSignature::~TaskSignature() {}

/**
 *
 * @param context
 * @return
 */
TaskSignature::TASK_RESULT TaskSignature::execute(core::Context *context) {

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	SignatureView view;
	core::WaitView waitView;
	TASK_RESULT result = EXIT;
	int res;
	std::string bitmap = "";
	unsigned char status = 0x00;

	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle(context->getDictionary()->getToken("enter_signature"));
	view.setBodyMessage(" ");

	AlertViewTimeOut alertView;

	alertView.setHeaderTitle(context->getCurrentWorkflowName());
	alertView.setBodyTitle("APROBADA" );
	alertView.setHideButtons();
	alertView.setTimeOut(1);
	alertView.show(AlertViewTimeOut::TYPE_OK);


#if defined(_MX925) || defined(_P400)
	while(result == EXIT) {
		switch( (res = view.show()) ) {
		case core::BaseView::OK:
			result = SUCCESS;
			status = 0x00;
			bitmap =  view.getVarValue("signatureFile");
			waitView.setHeaderTitle(context->getCurrentWorkflowName());
			waitView.setBodyTitle(context->getDictionary()->getToken("sendingSignature"));
			waitView.show();
			break;
		case core::BaseView::TIMEOUT:
			result = TIMEOUT;
			status = 0x01;
			break;
		case core::BaseView::ERROR:
			result = FAILURE;
			status = 0x02;
			break;
		case core::BaseView::CANCEL:
			result = CANCEL;
			status = 0x03;
			break;
		case core::BaseView::BACK:
			result = EXIT;
			break;
		}
	}
#elif _P200
	result = SUCCESS;
	status = 0x00;
	bitmap =  "";
	waitView.setHeaderTitle(context->getCurrentWorkflowName());
	waitView.setBodyTitle(context->getDictionary()->getToken("sendingSignature"));
	waitView.show();
#endif


	td->setIntVar("FIR_RESPONSE_P4",status);
	td->setTextVar("FIR_RESPONSE_P5",bitmap);


	return result;
}

