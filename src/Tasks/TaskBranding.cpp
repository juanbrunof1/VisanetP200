// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskBranding.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/RemoveCardView.h"
#include "../UI/AlertViewTimeOut.h"
#include "../Thread/Thread.h"
#include "../Utils/Converter.h"
#include "../UI/BrandingImageView.h"
#include <log/liblog.h>

TaskBranding::~TaskBranding() {}

TaskBranding::TASK_RESULT TaskBranding::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

	LOGF_TRACE("Line %d, *** TaskBranding *******", __LINE__);
	BrandingImageView brandView;
	brandView.setBodyTitle("VISANET");
	brandView.setBodyMessage("Branding Mx");
	brandView.show();


	
/*
	std::map<int, std::string> entry_mode;
	entry_mode[TransactionData::ENTRY_MODE_UNDEF] = "ENTRY_MODE_UNDEF";
	entry_mode[TransactionData::ENTRY_MODE_MSR] = "ENTRY_MODE_MSR";
	entry_mode[TransactionData::ENTRY_MODE_CHIP] = "ENTRY_MODE_CHIP";
	entry_mode[TransactionData::ENTRY_MODE_MANUAL] = "ENTRY_MODE_MANUAL";
	entry_mode[TransactionData::ENTRY_MODE_FORCE_MSR] = "ENTRY_MODE_FORCE_MSR";
	entry_mode[TransactionData::ENTRY_MODE_FORCE_CHIP] = "ENTRY_MODE_FORCE_CHIP";
	entry_mode[TransactionData::ENTRY_MODE_CTLS] = "ENTRY_MODE_CTLS";
	entry_mode[TransactionData::ENTRY_MODE_CTLS_MSR] = "ENTRY_MODE_CTLS_MSR";


	LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> %s", entry_mode[td->entryMode].c_str());

	switch(td->entryMode){
		case TransactionData::ENTRY_MODE_CHIP: {
			if (context->getEmvManager()->isCardInserted()) {

					RemoveCardView view;
					view.setHeaderTitle("VISANET");
					view.setBodyTitle(td->getTextVar("CMD_CardRemove1"));
					view.show();

					context->getEmvManager()->waitForCardRemoval(15000);

					while (context->getEmvManager()->isCardInserted()) {
						vfisysinfo::sysPlaySound(45, 200, 100);
						usleep(200);
					}
					context->getEmvManager()->stopTransaction();

					td->setIntVar("codeStatus", 0x00);
				}
				else {
					td->setIntVar("codeStatus", 0x01);
				}
			}
			break;
		case TransactionData::ENTRY_MODE_CTLS:{
				context->getEmvCtlsManager()->stopTransaction();
				if(Converter::AsciiToHex(td->getTextVar("CMD_CardRemove1")) != "00"){
					AlertViewTimeOut alertView;
					alertView.setHeaderTitle("VISANET");
					alertView.setBodyTitle(td->getTextVar("CMD_CardRemove1"));
					alertView.setHideButtons();
					alertView.setTimeOut(1);
					alertView.show(AlertViewTimeOut::TYPE_ERROR);
				}
				td->setIntVar("codeStatus", 0x00);
			}
			break;
		case TransactionData::ENTRY_MODE_MSR:
		case TransactionData::ENTRY_MODE_FORCE_MSR:
		case TransactionData::ENTRY_MODE_FORCE_CHIP:
		case TransactionData::ENTRY_MODE_CTLS_MSR:
		case TransactionData::ENTRY_MODE_MANUAL:
		case TransactionData::ENTRY_MODE_UNDEF:{
				if(Converter::AsciiToHex(td->getTextVar("CMD_CardRemove1")) != "00"){
					AlertViewTimeOut alertView;
					alertView.setHeaderTitle("VISANET");
					alertView.setBodyTitle(td->getTextVar("CMD_CardRemove1"));
					alertView.setHideButtons();
					alertView.setTimeOut(1);
					alertView.show(AlertViewTimeOut::TYPE_ERROR);
				}
				td->setIntVar("codeStatus", 0x01);
			}
			break;
		}
*/



	return SUCCESS;

}
