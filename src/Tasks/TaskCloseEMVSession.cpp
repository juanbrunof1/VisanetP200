// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskCloseEMVSession.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/RemoveCardView.h"
#include "../UI/AlertViewTimeOut.h"
#include "../Thread/Thread.h"
#include "../Utils/Converter.h"
#include <unistd.h>  //pgc 22May21
#include <sysinfo/sysinfo.h>

TaskCloseEMVSession::~TaskCloseEMVSession() {}

TaskCloseEMVSession::TASK_RESULT TaskCloseEMVSession::execute(core::Context *context) {
	int ret_val = -1;  // PGC BACKLIGHT 10Nov21
	
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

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
					std::string sCardRemove = td->getTextVar("CMD_CardRemove1");
					if (sCardRemove.compare("") == 0) {
						sCardRemove = "CANCELADA, RETIRE SU TARJETA";
					}
					view.setHeaderTitle("VISANET");
					view.setBodyTitle(sCardRemove);
					view.show();

					context->getEmvManager()->waitForCardRemoval(5000);

					while (context->getEmvManager()->isCardInserted()) {
						vfisysinfo::sysPlaySound(45, 200, 100);
						//jbf tempo usleep(200);
							usleep(200);
					}
					context->getEmvManager()->stopTransaction();

					td->setIntVar("codeStatus", 0x00);
				}
				else {
					td->setIntVar("codeStatus", 0x01);
				}
				td->entryMode = TransactionData::ENTRY_MODE_UNDEF;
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

	return SUCCESS;

}
