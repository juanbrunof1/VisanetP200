// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskPresentCard.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../UI/PresentCardView.h"
#include "../Thread/Thread.h"
#include "../Utils/Converter.h"
#include "../Utils/Led.h"
#include "../VSApplication.h"

#include "../UI/AlertView.h"
#include <sysinfo/sysinfo.h>

TaskPresentCard::~TaskPresentCard() {}

TaskPresentCard::TASK_RESULT TaskPresentCard::execute(core::Context *context) {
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
	core::Table *table=NULL;
	char sqlQuery[200];
	int volume = VSApplication::instance()->getBeepVolume();
	int ret_val = -1;  // PGC BACKLIGHT 10Nov21

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21

	view.setHeaderTitle("VENTA");

	// Add Default Scheme List
	view.addSchemes("Visanet");
	view.addSchemes("Visa_debit");

	td->baseAmount = td->getTextVar("CMD_PrompMessage3");
	long double amount =  Converter::StrToLongInt(td->baseAmount.c_str());
    //long long IT_CTLSLIM = Converter::StrToInt<unsigned long long>(td->getTextVar("CF1_IT_CTLSLIM"));
	long double cashback = Converter::StrToLongInt(td->getTextVar("CMD_PrompMessage4").c_str());
	//long double tip = Converter::StrToLongInt(td->getTextVar("CMD_PrompMessage4").c_str());

	long double formatAmount = amount + cashback;
	LOGF_TRACE("TOTAL Base + Cashback = %ld", amount + cashback);	
	//long double formatAmount = amount / 100.0;
	formatAmount = amount + cashback / 100.0;
	//std::string baseAmount = Converter::formatToThousands(amount + tip,',','.');
	std::string baseAmount = Converter::formatToThousands(amount + cashback,',','.');
	

	LOGF_TRACE("amount = %ld", amount);
	LOGF_TRACE("cashback = %ld", cashback);
	//LOGF_TRACE("td->baseAmount = %s", td->baseAmount.c_str());
	//LOGF_TRACE("CMD_PrompMessage4 = %s", td->getTextVar("CMD_PrompMessage4").c_str());
	LOGF_TRACE("TOTAL Base + Cashback = %ld", amount + cashback);
	LOGF_TRACE("-----formatAmount = %f", formatAmount);

	// Load Currency Symbol from DataBase
	//std::string currCode = td->getTextVar("CFO_REQUEST_P2").c_str();
    // Added by Bruno Fuentes 23NOV19
	std::string currCode = td->getTextVar("CMD_PrompMessage13").c_str();
	if (currCode.length() <= 0) {
		currCode = td->getTextVar("CFO_REQUEST_P2").c_str();
	}
	// Added by Bruno Fuentes 23NOV19
    LOGF_TRACE("Line %d, ***DATO SIMBOLO MONEDA: %s**********************", __LINE__, currCode.c_str());	
	
	// Load CTLS Config from DataBase

	unsigned long long IT_CTLSLIM = Converter::StrToInt<unsigned long long>(td->getTextVar("CF1_IT_CTLSLIM"));
	unsigned long long IT_CTLSLIMCVM = Converter::StrToInt<unsigned long long>(td->getTextVar("CF1_IT_CTLSLIMCVM"));
	unsigned long long IT_CTLSLIMFLOOR = Converter::StrToInt<unsigned long long>(td->getTextVar("CF1_IT_CTLSLIMFLOOR"));
	unsigned long long IT_CTLSLIMNOCVM = Converter::StrToInt<unsigned long long>(td->getTextVar("CF1_IT_CTLSLIMNOCVM"));
	bool CTLSON = td->getTextVar("CF1_CTLSON") == "1";
	//bool ES_CONFI_AMOUN = td->getTextVar("CF1_ES_CONFI_AMOUN") == "1";

	LOGF_TRACE("IT_CTLSLIM = %ld", IT_CTLSLIM);
	LOGF_TRACE("IT_CTLSLIMCVM = %ld", IT_CTLSLIMCVM);
    LOGF_TRACE("IT_CTLSLIMFLOOR = %ld", IT_CTLSLIMFLOOR);
	LOGF_TRACE("IT_CTLSLIMNOCVM = %ld", IT_CTLSLIMNOCVM);

	LOGF_TRACE("-----formatAmount = %f", formatAmount);

	//bool CTLSON = td->getTextVar("CF1_CTLSON") == "1";

	td->setIntVar("noCVM", 0x00); //if CTLS and mount > IT_CTLSLIMNOCVM will be set in x01.
	td->setIntVar("CVMdata", 0x00); //if CTLS and mount > IT_CTLSLIMCVM will be set in x01.

	std::string messageBoby = "MONTO: " + currCode + " " + baseAmount;
	view.setBodyTitle(messageBoby.c_str());

	if(MSR_DataAvailable()==1) {
		MSR_Deactivate();
	}

	if(context->getEmvManager()->isCardInserted()){
		context->getEmvManager()->stopTransaction();
	}

	if(td->entryMode==td->ENTRY_MODE_FORCE_CHIP) {
		LOGF_TRACE("Line %d, *** entryMode = ENTRY_MODE_FORCE_CHIP ***", __LINE__);
		view.supportMSR(false);
		view.supportEMVCt(true);
		view.supportEMVCtls(false);
		mask = CTS_CHIP;
		view.setBodyMessage(context->getDictionary()->getToken("insert_card"));
	}
	else if(td->entryMode==td->ENTRY_MODE_FORCE_MSR) {
		LOGF_TRACE("Line %d, *** entryMode = ENTRY_MODE_FORCE_MSR ***", __LINE__);
		view.supportMSR(true);
		view.supportEMVCt(false);
		view.supportEMVCtls(false);
		mask = CTS_MSR;
		view.setBodyMessage(context->getDictionary()->getToken("swipe_card"));
	}
	else {
		LOGF_TRACE("Line %d, *** entryMode = else-NoForzado ***", __LINE__);
		view.supportMSR(td->configOptions[1]);				// Bit 1: Activar Lector De Banda
		mask |= td->configOptions[1] ? CTS_MSR : 0;			// Bit 1: Activar Lector De Banda
		view.supportManual(td->configOptions[2]);			// Bit 2: Activar Captura De Teclado
		view.supportEMVCt( td->configOptions[6] == 0);		// Bit 6: Activar Lector De Chip
		mask |= (td->configOptions[6] == 0) ? CTS_CHIP : 0; // Bit 6: Activar Lector De Chip

		view.setCtlsLedOff();
		view.supportEMVCtls(false);
		Led::Off();

		if(CTLSON){  // Habilita funcionalidad contactless

	        LOGF_TRACE("-----formatAmount = %f", formatAmount);

			if (formatAmount >= IT_CTLSLIMFLOOR && formatAmount <= IT_CTLSLIM) {
				
				LOGF_TRACE("Line %d, *** formatAmount = %f ***", __LINE__, formatAmount);

				if(!core::utils::isCtlsCapable()) {
					context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("trx_not_supported"));
					td->setIntVar("codeStatus", 0x00);
					return FAILURE;
				}

				mask |= CTS_CTLS;
				view.setCtlsLedOn();
				view.supportEMVCtls(true);
				Led::On();
				view.setBodyMessage("INSERTE, DESLICE O PRESENTE TARJETA");//TODO revisar esto �CMD_CardRequest?

			} else {
				view.setBodyMessage(td->getTextVar("CMD_PrompMessage1").c_str());//TODO revisar esto �CMD_CardRequest?
			}
		} else {
			view.setBodyMessage(td->getTextVar("CMD_PrompMessage1").c_str());//TODO revisar esto �CMD_CardRequest?
		}

		sprintf(sqlQuery, "select * from CURRENCIES where recid=%d", 1);
		if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
		if(table->moveNext()!=core::Table::SUCCESS) goto End;


		long long amount =  Converter::StrToLongInt(td->baseAmount.c_str());
		long long cashback = Converter::StrToLongInt(td->getTextVar("CMD_PrompMessage4").c_str());			// Es cashback en la pr�ctica!!!!
		char total[12+1];
		unsigned char ucTransType = 0x00; // jbf 20200217 manejo de Vuelto -cashback-
		
		sprintf(total, "%ld", amount+cashback);
		
		// jbf 20200217 manejo de Vuelto -cashback-
		if (cashback > 0) {
			ucTransType = 0x09;
		}
		

		LOGF_TRACE("amount = %ld", amount);
		LOGF_TRACE("cashback = %ld", cashback);
		LOGF_TRACE("td->baseAmount = %s", td->baseAmount.c_str());
		LOGF_TRACE("CMD_PrompMessage4 = %s", td->getTextVar("CMD_PrompMessage4").c_str());
		LOGF_TRACE("TOTAL = %s", total);
		
		//LOGF_TRACE("ucTransType = %02X", ucTransType);
		LOGF_TRACE("ucTransType = 00");

		//LOGF_TRACE("MONTO TOTAL: %s   BASE: %ld - %s  CASHBACK: %ld - s", total, amount, td->baseAmount.c_str(), cashback, td->getTextVar("CMD_PrompMessage4").c_str());

		//CTLS needs to be setup before calling TEC selection
		LOGF_TRACE("CTLS START TRX = %d", context->getEmvCtlsManager()->startTransaction(
													0,
													//ucTransType, // jbf 20200217 manejo de Vuelto -cashback-
													core::utils::getDate("YYMMDD"),
													td->trxTime,
													dbHelpers::getTrxSequenceNumber(context->getParamsDB()),
													total,
													td->getTextVar("CMD_PrompMessage4"),
													"320",
													atoi(table->getCurrentRow()->getFieldValue("precision").c_str())));
	}

	if(this->startTecSelection(mask)!=SUCCESS) goto End;
	// {
	//	LOGF_TRACE("this->startTecSelection(mask)!=SUCCESS");
	//	goto End;
	//}

	view.setTimeOut(td->timer.remainingMilliSeconds);
	//LOGF_TRACE("td->timer.remainingMilliSeconds = %d", td->timer.remainingMilliSeconds);
	view.show(&this->uiResult, &TaskPresentCard::uiAsyncCall_CB);
	//LOGF_TRACE("this->uiResult = %d", this->uiResult);

	this->uiResult = 0;

	while(1) {
		LOGF_TRACE("Waiting...");
		//LOGF_TRACE("this->uiResult = %d", this->uiResult);
		switch(this->uiResult) {
			case core::BaseView::CANCEL:
				td->setIntVar("codeStatus", 0x03);
				result = CANCEL;
				td->entryMode = td->ENTRY_MODE_UNDEF;
				view.abort();
				goto End;
			case core::BaseView::TIMEOUT:
				//LOGF_TRACE("case core::BaseView::TIMEOUT:");
				td->setIntVar("codeStatus", 0x99);
				result = TIMEOUT;
				td->entryMode = td->ENTRY_MODE_UNDEF;
				view.abort();
				goto End;
			case core::BaseView::KEY1:
			case core::BaseView::KEY2:
			case core::BaseView::KEY3:
			case core::BaseView::KEY4:
			case core::BaseView::KEY5:
			case core::BaseView::KEY6:
			case core::BaseView::KEY7:
			case core::BaseView::KEY8:
			case core::BaseView::KEY9:
			case core::BaseView::KEY10:
				if(td->configOptions[2]){ // Bit 2: Activar Captura De Numero De Tarjeta Por Teclado
					char temp[2+1];
					sprintf(temp, "%d", this->uiResult);
					strcpy(td->card_pan, temp);
					sprintf(temp, "%d", this->uiResult % 10);
					td->setTextVar("keyPressed",temp);
					td->entryMode = td->ENTRY_MODE_MANUAL;
					td->setIntVar("codeStatus", 0x00);
					result = SUCCESS;
					view.abort();
					goto End;
				}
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
			case CTS_NO_CHIP:
				if((context->getEmvManager()->isCardInserted()) && (td->configOptions[0]))
				{
					core::WaitView viewFallback;
					viewFallback.setHeaderTitle(context->getCurrentWorkflowName());
					viewFallback.setBodyTitle(context->getDictionary()->getToken("swipe_card"));
					viewFallback.show();
					context->getEmvManager()->waitForCardRemoval(0);
					LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>Fallback");
					td->setIntVar("codeStatus",0x05);
					td->entryMode = td->ENTRY_MODE_FORCE_MSR;
					td->fallBackEnabled = true;
					this->setJumpToTask("PresentCard");
					vfisysinfo::sysBeepError(volume);
					cts_StopSelection();
					return SUCCESS;
				}
				td->setIntVar("codeStatus", 0x01);
				context->getDictionary()->setToken("core_task_failed","ERROR DE LECTURA DE CHIP");
				result = FAILURE;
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
		LOGF_TRACE("opcion elegida = CTS_MSR");
		td->entryMode = td->ENTRY_MODE_MSR;
		waitView.setBodyTitle("PROCESANDO...");
		waitView.show();
	}
	else if(tec==CTS_CHIP) {
		LOGF_TRACE("opcion elegida = CTS_CHIP");
		td->entryMode = td->ENTRY_MODE_CHIP;
		waitView.setBodyTitle("NO RETIRAR TARJETA");
		waitView.show();
	}
	else if(tec==CTS_CTLS) {
		LOGF_TRACE("opcion elegida = CTS_CTLS");
		td->entryMode = td->ENTRY_MODE_CTLS;
		view.setTimeOut(1);
		view.setCtlsLedOn(4);
		view.show();

		td->baseAmount = td->getTextVar("CMD_PrompMessage3");
		//unsigned long long amount1 =  Converter::StrToLongInt(td->baseAmount.c_str());
		unsigned long long amount1 = Converter::StrToInt<unsigned long long>(td->baseAmount.c_str());
		unsigned long long cashback1 = Converter::StrToInt<unsigned long long>(td->getTextVar("CMD_PrompMessage4").c_str());

		unsigned long long totalAmount = amount1 + cashback1;
		LOGF_TRACE("totalAmount = %ld", totalAmount);
		LOGF_TRACE("IT_CTLSLIMNOCVM = %ld", IT_CTLSLIMNOCVM);

		if (totalAmount > IT_CTLSLIMNOCVM) {
			LOGF_TRACE("modifica valor del nCVM");
			td->setIntVar("noCVM", 0x01);
		}
		Led::Off();
	}
/*	
	// jbf 20191226 TEST ONLY
	td->setIntVar("noCVM", 0x01);
*/	
End:
	//LOGF_TRACE("End:");
	if(table) delete table;
	cts_StopSelection();
	return result;

}

TaskPresentCard::TASK_RESULT TaskPresentCard::startTecSelection(int mask) {
	int result;
	unsigned char options[10];

	core::Table *table=NULL;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

	memset(options, 0, sizeof(options));
	options[6] = CTS_PURE_CARD_DETECTION;
	options[8]= 0xff;							//TIMEOUT lectura MSR, exclusivo UX
	options[9]= 0xff;

	LOGF_TRACE("TOUT de Enter Data: %s === %d", td->getTextVar("CFO_REQUEST_P6").c_str(),(int)td->getTextVar("CFO_REQUEST_P6").c_str()[0]);
	int tout = (int)td->getTextVar("CFO_REQUEST_P6").c_str()[0];
	//LOGF_TRACE("startTecSelection.tout = %d", tout);
	result = cts_StartSelection(mask, tout, NULL, NULL, options, sizeof(options));
	//LOGF_TRACE("startTecSelection.cts_StartSelection.result = %d", result);
	if(result!=CTS_OK) return FAILURE;
	// {
	//	LOGF_TRACE("startTecSelection.cts_StartSelection.result!=CTS_OK = %d", result);
	//	return FAILURE;
	//}
	return SUCCESS;

}

void TaskPresentCard::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) {
	int *result = (int*) data;

	//LOGF_TRACE("uiAsyncCall_CB.type = %d", type);
	//LOGF_TRACE("uiAsyncCall_CB.result = %d", result);
	//LOGF_TRACE("uiAsyncCall_CB.uidata.result = %d", uidata.result());
	*result = uidata.result();
}
