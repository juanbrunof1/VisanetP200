// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskReadChipCard.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../UI/ScrollListViewChip.h"
#include <Application/error.h>
#include "../UI/AlertViewTimeOut.h"
#include "../VSApplication.h"
#include "../Utils/Info.h"
#include <sysinfo/sysinfo.h>

TaskReadChipCard::~TaskReadChipCard() {}

int emvAppSelection_CB(std::vector <std::string>* labels);
int remaingTime = 100;

/**
 * Internally fires the Application Selection process. It also gets the PAN and ExpDate from the card.
 * @param context
 * @return
 */
TaskReadChipCard::TASK_RESULT TaskReadChipCard::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
		this->context = context;
		TASK_RESULT result;
		char temp[50];
		int i;
		std::string tracktemp;
		core::EMVManager:: EMV_RESULT emvResult;
		AlertViewTimeOut alertView;
		int volume = VSApplication::instance()->getBeepVolume();
		int ret_val = -1;  // PGC BACKLIGHT 10Nov21
		std::string tagTmp9F06; //PG 17Nov21 Bug substr 
		std::string tagTmpDF64; //PG 17Nov21 Bug substr 
		std::string tag9F06;    //PG 17Nov21 Bug substr 
		std::string tagDF64;    //PG 17Nov21 Bug substr 

		ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
		LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
		ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
		LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21

		remaingTime = td->timer.remainingMilliSeconds;
		//LOGF_TRACE("remaingTime = %d", remaingTime);

		if(td->entryMode!=td->ENTRY_MODE_CHIP) return(SUCCESS);
		td->setIntVar("statusTransaction",0);
		context->getEmvManager()->setAppSelection_CB(&emvAppSelection_CB);
		emvResult = context->getEmvManager()->startTransaction(0,
															  core::utils::getDate("YYMMDD"),
															  td->trxTime,
															  dbHelpers::getTrxSequenceNumber(context->getParamsDB()));
		LOGF_TRACE("EMV startTransaction = %d", emvResult);
		emvResult = context->getEmvManager()->selectApplication();
		LOGF_TRACE("EMV selectApplication = %d", emvResult);

		switch(emvResult)	{
			case core::EMVManager::FALLBACK:
				if(td->configOptions[0]){				// Bit 0: Activar FallBack
					/*05 Recuperada por FallBACK*/
					LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Fallback");
					td->setIntVar("codeStatus",0x05);
					td->entryMode = td->ENTRY_MODE_FORCE_MSR;
					td->fallBackEnabled = true;
					vfisysinfo::sysBeepError(volume);
					this->setJumpToTask("PresentCard");
				}
				return SUCCESS;

			case core::EMVManager::BLOCKED:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Card Blocked");
				//context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("core_emv_blocked"));
				context->getDictionary()->setToken("core_task_failed","NO ACEPTADA");
				td->setIntVar("codeStatus",0x99);
				return FAILURE;

			case core::EMVManager::APP_BLOCKED:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> App Blocked");
				vfisysinfo::sysBeepError(volume);

				/** SHOW ALERT VIEW **/
				alertView.setTimeOut(1);
				alertView.setHeaderTitle("SELECCIONE APLICACION");
				alertView.setBodyTitle("APLICACION BLOQUEADA");
				alertView.setHideButtons(false);
				alertView.show(AlertViewTimeOut::TYPE_ERROR);

				/** UPDATE ELAPSE TIMER **/
				td->timer.elapsedMilliSeconds =  DateTime::getCurrentMilliSeconds() - td->timer.startTime;
				//LOGF_TRACE("td->timer.elapsedMilliSeconds = %d", td->timer.elapsedMilliSeconds);
				td->timer.remainingMilliSeconds = td->timer.fullMilliSeconds - td->timer.elapsedMilliSeconds;
				//LOGF_TRACE("td->timer.fullMilliSeconds = %d", td->timer.fullMilliSeconds);
				//LOGF_TRACE("td->timer.remainingMilliSeconds = %d", td->timer.remainingMilliSeconds);

				this->setJumpToTask("ReadChipCard");
				return SUCCESS;

			case core::EMVManager::DECLINED:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Decline");
				td->setIntVar("statusTransaction",1);
				context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("core_emv_declined"));
				return FAILURE;


			case core::EMVManager::FAILURE:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Failure");
				td->setIntVar("statusTransaction",1);
				result = FAILURE;
				break;

			case core::EMVManager::TIMEOUT:
			case core::EMVManager::CANCEL:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Timeout or Cancel");
				td->setIntVar("codeStatus",0x99);
				return TIMEOUT;

			case core::EMVManager::SUCCESS:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>SUCCESS");
				result=SUCCESS;
				break;
		}

		emvResult = context->getEmvManager()->readApplicationData();
		LOGF_TRACE("EMV readApplicationData = %d", emvResult);

        // PG 17Nov21 Bug substr
		//std::string tag9F06 = context->getEmvManager()->getTag(0x9F06, true).substr(10,4); // VISA INTERLINK
		//LOGF_TRACE("9F06 = %s", tag9F06.c_str());

		tagTmp9F06 = context->getEmvManager()->getTag(0x9F06, true); // VISA INTERLINK
		LOGF_TRACE("tmp9F06 = %s", tagTmp9F06.c_str());
		if (tagTmp9F06.length() == 0) {
			LOGF_TRACE("9F06 = %s", tagTmp9F06.c_str());
			return FAILURE;
		}
		else		
		{
			tag9F06 = tagTmp9F06.substr(10,4);  // VISA INTERLINK
		}
		LOGF_TRACE("9F06 = %s", tag9F06.c_str());

		//std::string tagDF64 = context->getEmvManager()->getTag(0xDF64, true).substr(0,4); 
		//LOGF_TRACE("TAG DF64 %s", tagDF64.c_str());

		tagTmpDF64 = context->getEmvManager()->getTag(0xDF64, true); 
		LOGF_TRACE("TAG tmp DF64 %s", tagTmpDF64.c_str());
		if (tagTmpDF64.length() == 0) {
			LOGF_TRACE("9F06 = %s", tag9F06.c_str());
			return FAILURE;
		}
		else		
		{
			tagDF64 = tagTmpDF64.substr(0,4);
		}
		LOGF_TRACE("TAG DF64 %s", tagDF64.c_str());
		// PG 17Nov21 Bug substr

		if(tagDF64.compare("6985") == 0 || tag9F06.compare("3010") == 0){
			LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Not Acepted");
			context->getDictionary()->setToken("core_task_failed","NO ACEPTADA");
			td->setIntVar("codeStatus",0x99);
			return FAILURE;
		}

		switch(emvResult)	{
			case core::EMVManager::FALLBACK:
				if(td->configOptions[0]){		// Bit 0: Activar FallBack
					td->entryMode = td->ENTRY_MODE_FORCE_MSR;
					td->fallBackEnabled = true;
					vfisysinfo::sysBeepError(volume);
					this->setJumpToTask("PresentCard");
					LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>FALLBACK");
				}
				return SUCCESS;

			case core::EMVManager::BLOCKED:
				//core::Error::setDescription(context->getDictionary()->getToken("core_emv_blocked"));
				core::Error::setDescription("NO ACEPTADA");
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>BLOCKED");
				return FAILURE;

			case core::EMVManager::DECLINED:
				core::Error::setDescription(context->getDictionary()->getToken("core_emv_declined"));
				td->setIntVar("statusTransaction",1);
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>DECLINED");
				return FAILURE;


			case core::EMVManager::FAILURE:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>FAILURE");
				td->setIntVar("statusTransaction",1);
				result = FAILURE;
				break;

			case core::EMVManager::SUCCESS:
				LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>SUCCESS");
				result=SUCCESS;
				break;

		}

		//<<EVS 24 MARZO 17

		std::string appLabelConvert = context->getEmvManager()->getTag(0x50, true);
		std::string tmp;
		const char *c = appLabelConvert.c_str();
		unsigned int x;
		while(*c != 0) {
			sscanf(c, "%2X", &x);
			tmp += x;
			c += 2;
		}

		//EVS>>


		strcpy(td->card_pan, context->getEmvManager()->getPAN().c_str());
		td->setTextVar("nroCard",td->card_pan);
		strcpy(td->card_exp_date, context->getEmvManager()->getExpDate().c_str());




			LOGF_TRACE("TRACK2 - td = %s", td->card_track2);

			return result;

	}


	int emvAppSelection_CB(std::vector <std::string>* labels) {
		ScrollListViewChip view;
		int i = 1;

		view.setHeaderTitle("SELECCIONE APLICACION");

		for(std::vector<std::string>::iterator it = labels->begin(); it != labels->end(); ++it) {
			view.addSelectOption((*it).c_str(), i++);
		}
		view.setTimeOut(remaingTime);
		int result = view.show();
		return result;

	}
