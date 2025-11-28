// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskEMVCtls_ContinueOffline.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../UI/AlertView.h"
#include "../VSApplication.h"
#include <sysinfo/vfisyspm.h>

TaskEMVCtls_ContinueOffline::~TaskEMVCtls_ContinueOffline() {}

void CambioMoneda(std::string &input, std::string spais, std::string smoneda);
//bool isBinMC(core::Context *context, std::string binCurrent);
//bool isBinVisa(core::Context *context, std::string binCurrent);
bool validaBin(core::Context *context, std::string binCurrent, std::string str2Compare);

TaskEMVCtls_ContinueOffline::TASK_RESULT TaskEMVCtls_ContinueOffline::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result;
	core::EMVCtlsManager:: EMV_RESULT emvResult;
	bool isDemoMode = dbHelpers::isDemoMode(context->getParamsDB());
	int volume = VSApplication::instance()->getBeepVolume();

	
	char temp[50];
	int f55DataLength;  // Added by Patricia Gutierrez 15Dic19
	std::string F06;
	std::string F08;
	std::string F09;
	std::string F50;
	std::string F55;
	std::string F26;
	std::string F27;
	std::string F34;
	std::string F84;
	std::string auxTag;  // Patricia Gutierrez 15Dic19           		
	vfihtml::stringmap valuesNull;

	LOGF_TRACE("TaskEMVCtls_ContinueOffline");

	if(isDemoMode) return(SUCCESS);

	LOGF_TRACE("TaskEMVCtls_ContinueOffline");


	LOGF_TRACE("td->ENTRY_MODE = %d", td->entryMode);

	if(td->entryMode!=td->ENTRY_MODE_CTLS && td->entryMode!=td->ENTRY_MODE_CTLS_MSR) return(SUCCESS);
	//uiInvokeURL(valuesNull, "playWav.html");
	
	vfisysinfo::sysBeepNormal(volume); //Beep, By Juan Bruno 
	
	
	LOGF_TRACE("TaskEMVCtls_ContinueOffline");

	emvResult = context->getEmvCtlsManager()->continueOffline();

	LOGF_TRACE("TaskEMVCtls_ContinueOffline");

	if(context->getEmvCtlsManager()->getPassPay()){
		td->entryMode = TransactionData::ENTRY_MODE_CTLS_MSR;
		AlertView alertView;
		context->getDictionary()->setToken("core_task_failed","TARJETA INVALIDA");
		td->setIntVar("codeStatus",0x95);
		return FAILURE;
	}

	strcpy(td->card_pan, context->getEmvCtlsManager()->getPAN().c_str());
	td->setTextVar("nroCard",td->card_pan);
	strcpy(td->card_exp_date, context->getEmvCtlsManager()->getExpDate().c_str());
	strcpy(td->card_track2, context->getEmvCtlsManager()->getTrack2().c_str());

	LOGF_TRACE("TaskEMVCtls_ContinueOffline");

	td->setTextVar("TVR",context->getEmvCtlsManager()->getTag(0x95, true));
	td->setTextVar("TSI",context->getEmvCtlsManager()->getTag(0x9B, true));
	
	td->setTextVar("Form Factor",context->getEmvCtlsManager()->getTag(0x9F6E, true)); // Added by Patricia Guierrez 13Dic19
	td->setTextVar("CMV",context->getEmvCtlsManager()->getTag(0x9F34, true)); // Added by Patricia Guierrez 23Dic19

//	// jbf 20210327
//	td->setTextVar("DFNAME",context->getEmvCtlsManager()->getTag(0x84, true)); 

    // Patricia Gutierrez 153Dic19           		
	f55DataLength = (int) td->tlvFields.size();
	LOGF_TRACE("----------f55DataLength = %d", f55DataLength);
	// Patricia Gutierrez 15Dic19           		
	
	bool flagTag84 = false;
	std::string auxPan = td->card_pan;
	std::string auxBin = auxPan.substr(0, 6);
	LOGF_TRACE("----------auxBin = %s----------", auxBin.c_str());
	if (validaBin(context, auxBin, "MASTERCARD")) {
		flagTag84 = td->getTextVar("CF1_ENABLE_MC_TAG84") == "1";
		LOGF_TRACE("----------MCTAG84 = %s----------", (flagTag84) ? "ENABLED": "NOT_ENABLED");
	}
	else if (validaBin(context, auxBin, "VISA")) {
		flagTag84 = td->getTextVar("CF1_ENABLE_VISA_TAG84") == "1";
		LOGF_TRACE("----------VISATAG84 = %s----------", (flagTag84) ? "ENABLED": "NOT_ENABLED");
	}
	for(std::size_t index = 0; index < td->tlvFields.size(); index++){
		/*
		//auxTag = context->getEmvManager()->getTag(td->tlvFields[index], false);  // Patricia Gutierrez 07Ene19           		
		//if ((auxTag[0] == 0x9F) && (auxTag[1] == 0x34))   // Patricia Gutierrez 07Ene19           		
		if (index == 12)
		{  // Patricia Gutierrez 07Ene19          
            LOGF_TRACE("----------index del Tag9F34 = %d", index);	
			;  // Patricia Gutierrez 07Ene19           		
		} // Patricia Gutierrez 07Ene19           		
		else
		{
		    F55 += context->getEmvCtlsManager()->getTag(td->tlvFields[index], false);		
		} // Patricia Gutierrez 07Ene19           		
		*/
		LOGF_TRACE("getTag(%x)", td->tlvFields[index]);
		auxTag = context->getEmvCtlsManager()->getTag(td->tlvFields[index], false);
		LOGF_TRACE("auxTag = %s", auxTag.c_str());
		if (td->tlvFields[index] != 0x84 || (td->tlvFields[index] == 0x84 && flagTag84)) {
			LOGF_TRACE("----------auxTag = %s----------index = %x", auxTag.c_str(), index);
			F55 += auxTag;
		}
		LOGF_TRACE("----------index = %d----------index = %x", index, td->tlvFields[index]);
	}

	F08 = context->getEmvCtlsManager()->getTag(0x9F6E, false);   
	LOGF_TRACE("F08 = %s", F08.c_str());
	td->setTextVar("--------F08", F08);
	
	F09 = context->getEmvCtlsManager()->getTag(0x5F34, false);   
	LOGF_TRACE("F09 = %s", F09.c_str());
	td->setTextVar("--------F09", F09);	

    if (F08.length() > 0 )	
	{
		LOGF_TRACE("-------Existe VaLor en el tag 9F6E");
	    F55 += context->getEmvCtlsManager()->getTag(0x9F6E, false);  // Added by Patricia Gutierrez 15Dic19
	}
	
	// Added by Patricia Gutierrez 23Dic19
	F34 = context->getEmvCtlsManager()->getTag(0x9F34, false);
	LOGF_TRACE("TAG 9F34 = %s", F34.c_str());
	td->setTextVar("--------TAG 9F34", F34);

    if (F34.length() > 0 )	
	{
		LOGF_TRACE("-------Existe VaLor en el tag 9F34");
	  //F55 += context->getEmvCtlsManager()->getTag(0x9F6E, false);  // Added by Patricia Gutierrez 15Dic19
	}
	// Added by Patricia Gutierrez 23Dic19	

//	F55 += context->getEmvCtlsManager()->getTag(0x82, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x84, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x95, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9A, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9B, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9C, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x5F2A, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x5F34, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F02, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F03, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F09, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F10, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F1A, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F26, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F27, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F33, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F34, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F35, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F36, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F37, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F41, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F0D, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F0E, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F0F, false);
//  F55 += context->getEmvCtlsManager()->getTag(0x9F6E, false);  // Added by Patricia Gutierrez 15Dic19
//	F55 += context->getEmvCtlsManager()->getTag(0x9F7C, false);
//	F55 += context->getEmvCtlsManager()->getTag(0x9F66, false);


	LOGF_TRACE("F55 = %s", F55.c_str());
	td->setTextVar("F55", F55);


	// jbf 20101203
	std::string dMoneda = td->getTextVar("CMD_PrompMessage12").c_str();	
	std::string dPais   = td->getTextVar("CMD_PrompMessage11").c_str();

	//   Parametros:    Codigo Pais,    Codigo Moneda
	if ( (dMoneda.length() > 0) && (dPais.length() > 0) ) {
		std::string datoMoneda ("0000" + td->getTextVar("CMD_PrompMessage12"));	
		LOGF_TRACE("F55>> datoMoneda=%s", datoMoneda.c_str());
		std::string datoPais   ("0000" + td->getTextVar("CMD_PrompMessage11"));
		LOGF_TRACE("F55>> datoPais=%s", datoPais.c_str());
		CambioMoneda(F55, datoPais.substr(datoPais.length() - 4, 4), datoMoneda.substr(datoMoneda.length() - 4, 4));
	}

	LOGF_TRACE("F55 = %s", F55.c_str());
	td->setTextVar("F55", F55);


	F06 = context->getEmvCtlsManager()->getTag(0x9F06, true);
	LOGF_TRACE("F06 = %s", F06.c_str());
	td->setTextVar("F06", F06);

	F50 = context->getEmvCtlsManager()->getTag(0x50, true);
	LOGF_TRACE("F50 = %s", F50.c_str());
	td->setTextVar("F50", F50);

	F26 = context->getEmvCtlsManager()->getTag(0x9F26, true);
	LOGF_TRACE("F26 = %s", F26.c_str());
	td->setTextVar("F26", F26.c_str());

	F27 = context->getEmvCtlsManager()->getTag(0x9F27, true);
	LOGF_TRACE("F27 = %s", F27.c_str());
	td->setTextVar("F27", F27.c_str());

	td->setTextVar("card_name" , context->getEmvCtlsManager()->getTag(0x5F20, true).c_str());
	td->setIntVar("codeStatus",0x00);

	td->setTextVar("Form Factor" , context->getEmvCtlsManager()->getTag(0x9F6E, true).c_str());
    LOGF_TRACE("TAG 0x9F6E = %s", context->getEmvCtlsManager()->getTag(0x9F6E, true).c_str());  // Added by Patricia Gutierrez 13Dic19

	// jbf 20210327
	F84 = context->getEmvCtlsManager()->getTag(0x84, true);
	LOGF_TRACE("F84 = %s", F84.c_str());
	td->setTextVar("F84", F84.c_str());


	
	#if 0
	LOGF_TRACE("TAG 5A = %s", context->getEmvCtlsManager()->getTag(0x5A, false).c_str());
	LOGF_TRACE("TAG 9F20 = %s", context->getEmvCtlsManager()->getTag(0x9F20, false).c_str());
	LOGF_TRACE("TAG 95 = %s", context->getEmvCtlsManager()->getTag(0x95, false).c_str());
	LOGF_TRACE("TAG 6f = %s", context->getEmvCtlsManager()->getTag(0x6f, false).c_str());
	LOGF_TRACE("TAG 5f24 = %s", context->getEmvCtlsManager()->getTag(0x5f24, false).c_str());
	LOGF_TRACE("TAG 0x9F6B = %s", context->getEmvCtlsManager()->getTag(0x9F6B, false).c_str());
    #endif

	LOGF_TRACE("TaskEMVCtls_ContinueOffline emvResult= %d ",emvResult );

	switch(emvResult)	{
		case core::EMVCtlsManager::GO_ONLINE:
			td->emvTrxStatus = td->TRX_STATUS_GO_ONLINE;
#if 0
			if(context->getEmvManager()->getEncryptedPinBlock().size()) td->setTextVar("F52", context->getEmvManager()->getEncryptedPinBlock());
#endif
			break;

		case core::EMVCtlsManager::APPROVED_OFFLINE:
			td->emvTrxStatus = td->TRX_STATUS_APPROVED_OFFLINE;
			td->setTextVar("F38", "Y1");
			switch(td->trxType) {
				case TransactionData::TRX_TYPE_SALE:
				case TransactionData::TRX_TYPE_SALE_CTLS:
					td->trxType = TransactionData::TRX_TYPE_SALE_OFFLINE;
					break;
				//TODO: Implement other cases as needed
			}
			break;

		case core::EMVCtlsManager::FALLBACK:
			if(td->configOptions[0]){						// Bit 0: Activar FallBack
				td->entryMode = td->ENTRY_MODE_FORCE_MSR;
				td->fallBackEnabled = true;
				vfisysinfo::sysBeepError(volume);
				this->setJumpToTask("PresentCard");
			}
			return SUCCESS;

		case core::EMVCtlsManager::CANCEL:
			td->setIntVar("codeStatus",0x03);
			return CANCEL;

		case core::EMVCtlsManager::TIMEOUT:
			td->setIntVar("codeStatus",0x00);
			return TIMEOUT;

		case core::EMVCtlsManager::DECLINED:
			context->getDictionary()->setToken("core_task_failed",context->getDictionary()->getToken("core_emv_declined"));
			td->setIntVar("codeStatus",0x99);
			return FAILURE;

		case core::EMVCtlsManager::FAILURE:
			LOGF_TRACE("DSP RESULT %d", context->getEmvCtlsManager()->getCtlsResult());
			if(context->getEmvCtlsManager()->getCtlsResult() == 0xFC){
				td->entryMode = TransactionData::ENTRY_MODE_CTLS_MSR;
				td->setIntVar("codeStatus",0x95);
				return FAILURE;
			}
			else{
				td->setIntVar("codeStatus",0x99);
				return FAILURE;
			}


	}


	return SUCCESS;
}

void CambioMoneda(std::string &input, std::string spais, std::string smoneda)
{
    std::string tag1("9F1A02"); // country
    std::size_t found = input.find(tag1);
    if (found != std::string::npos) {
        input.replace(found + 6, 4, spais);
    }

    std::string tag2("5F2A02"); // currency
    found = input.find(tag2);
    if (found != std::string::npos) {
        input.replace(found + 6, 4, smoneda);
    }
    return;
}

/*
bool isBinMC(core::Context *context, std::string binCurrent) {
	return validaBin(context, binCurrent, "MASTERCARD");
}

bool isBinVisa(core::Context *context, std::string binCurrent) {
	return validaBin(context, binCurrent, "VISA");
}
*/

bool validaBin(core::Context *context, std::string binCurrent, std::string str2Compare)
{
	core::Database* db;
	core::Table *table=NULL;
	bool boolResult = false;
	
	// Load crBranding
	if(context->getParamsDB()->executeSQL("select * from crBranding;", &table) == Database::SUCCESS) {
		std::string varName="";
		while(table->moveNext()==Table::SUCCESS){
			Row* currentRow = table->getCurrentRow();
			std::string xbinLo  = currentRow->getFieldValue("binLo");
			std::string xbinHi  = currentRow->getFieldValue("binHi");
			std::string xissuer = currentRow->getFieldValue("issuer");
			LOGF_TRACE("binCurrent: %s   xbinLo: %s   xbinHi: %s   xissuer: %s", binCurrent.c_str(), xbinLo.c_str(), xbinHi.c_str(), xissuer.c_str());
			int r1 = binCurrent.compare(xbinLo);
			LOGF_TRACE("binCurrent.compare(xbinLo) = %d", r1);
			int r2 = binCurrent.compare(xbinHi);
			LOGF_TRACE("binCurrent.compare(xbinHi) = %d", r2);
			if ( r1 >= 0 ) {
				if ( r2 <= 0 ) {
					varName = xissuer;
					break;
				}
			}
		}
		delete table;
		table = NULL;
		
		// converting string to upper
		LOGF_TRACE("varName: %s", varName.c_str());
		for(int i = 0; i < varName.length(); i++){
			varName[i] = toupper(varName[i]);
		}
		LOGF_TRACE("varName: %s", varName.c_str());
		if (varName.compare(str2Compare) == 0) {
			boolResult = true;
		}
		LOGF_TRACE("boolResult: %s", (boolResult) ? "TRUE" : "FALSE");
	}
	LOGF_TRACE("RETURN boolResult: %s", (boolResult) ? "TRUE" : "FALSE");
	return boolResult;
	
}


