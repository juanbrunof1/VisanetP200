// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskAssembleField55.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../Thread/Thread.h"
#include "../Utils/Converter.h"
TaskAssembleField55::~TaskAssembleField55() {}

void CambioDeMoneda(std::string &input, std::string spais, std::string smoneda);
//bool isBin_MC(core::Context *context, std::string binCurrent);
//bool isBin_Visa(core::Context *context, std::string binCurrent);
bool valida_Bin(core::Context *context, std::string binCurrent, std::string str2Compare);


TaskAssembleField55::TASK_RESULT TaskAssembleField55::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result;
	core::EMVManager:: EMV_RESULT emvResult;
	std::string F55;
	std::string F06;
	std::string F50;
	std::string F26;
	std::string F27;
	std::string IAC;
	std::string TAC;
	std::string TSI;
//	std::string F4F;

	std::string auxTag;

	bool isDemoMode = dbHelpers::isDemoMode(context->getParamsDB());

	if(isDemoMode) return(SUCCESS);

	if(td->entryMode!=td->ENTRY_MODE_CHIP) return(SUCCESS);

	bool flagTag84 = false;
	std::string auxPan = td->card_pan;
	std::string auxBin = auxPan.substr(0, 6);
	LOGF_TRACE("----------auxBin = %s----------", auxBin.c_str());
	if (valida_Bin(context, auxBin, "MASTERCARD")) {
		flagTag84 = td->getTextVar("CF1_ENABLE_MC_TAG84") == "1";
		LOGF_TRACE("----------MCTAG84 = %s----------", (flagTag84) ? "ENABLED": "NOT_ENABLED");
	}
	else if (valida_Bin(context, auxBin, "VISA")) {
		flagTag84 = td->getTextVar("CF1_ENABLE_VISA_TAG84") == "1";
		LOGF_TRACE("----------VISATAG84 = %s----------", (flagTag84) ? "ENABLED": "NOT_ENABLED");
	}
	LOGF_TRACE("Antes for F55 = %s", F55.c_str());
	// Juan Bruno Fuentes
	for(std::size_t index = 0; index < td->tlvFields.size(); index++){
		LOGF_TRACE("getTag(%x)", td->tlvFields[index]);
		auxTag = context->getEmvManager()->getTag(td->tlvFields[index], false);
		LOGF_TRACE("auxTag = %s", auxTag.c_str());
		if (td->tlvFields[index] != 0x84 || (td->tlvFields[index] == 0x84 && flagTag84)) {
			LOGF_TRACE("----------auxTag = %s----------index = %x", auxTag.c_str(), index);
			F55 += auxTag;
		}
		LOGF_TRACE("Ciclo F55 = %s", F55.c_str());
	}

/*	for(std::size_t index = 0; index < td->tlvFields.size(); index++){
		auxTag = context->getEmvManager()->getTag(td->tlvFields[index], false);
		if ((auxTag[0] == 0x9F) && (auxTag[1] == 0x1A)) {
		}
		if ((auxTag[0] == 0x5F) && (auxTag[1] == 0x2A)) {
		}
	}
*/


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
		CambioDeMoneda(F55, datoPais.substr(datoPais.length() - 4, 4), datoMoneda.substr(datoMoneda.length() - 4, 4));
	}





	// jbf 20210327
//	bool VISATAG84 = td->getTextVar("CF1_ENABLE_VISA_TAG84") == "1";
//	bool MCTAG84 = td->getTextVar("CF1_ENABLE_MC_TAG84") == "1";
//	LOGF_TRACE("----------VISATAG84 = %s            MCTAG84 = %s----------", (VISATAG84) ? "ENABLED": "NOT_ENABLED" , (MCTAG84) ? "ENABLED": "NOT_ENABLED");
//	F55 += context->getEmvManager()->getTag(0x84, false);  
	// jbf 20210327 pan




//	F55 += context->getEmvManager()->getTag(0x5F2A, false);
//	F55 += context->getEmvManager()->getTag(0x82, false);
//	F55 += context->getEmvManager()->getTag(0x95, false);
//	F55 += context->getEmvManager()->getTag(0x9A, false);
//	F55 += context->getEmvManager()->getTag(0x9C, false);
//	F55 += context->getEmvManager()->getTag(0x9F02, false);
//	F55 += context->getEmvManager()->getTag(0x9F03, false);
//	F55 += context->getEmvManager()->getTag(0x9F10, false);
//	F55 += context->getEmvManager()->getTag(0x9F1A, false);
//	F55 += context->getEmvManager()->getTag(0x9F26, false);
//	F55 += context->getEmvManager()->getTag(0x9F27, false);
//	F55 += context->getEmvManager()->getTag(0x9F33, false);
//	F55 += context->getEmvManager()->getTag(0x9F34, false);
//	F55 += context->getEmvManager()->getTag(0x9F36, false);
//	F55 += context->getEmvManager()->getTag(0x9F37, false);
//	F55 += context->getEmvManager()->getTag(0x9F41, false);
//	F55 += context->getEmvManager()->getTag(0x5F34, false);






// jbf 20210327
	//F55 += context->getEmvManager()->getTag(td->tlvFields[index], false);	




	LOGF_TRACE("F55 = %s", F55.c_str());
	td->setTextVar("F55", F55);


//	F4F = context->getEmvManager()->getAIDEmvAppSelection();
//	LOGF_TRACE("F4F = %s", F4F.c_str());
//	td->setTextVar("F4F", F4F);

	F06 = context->getEmvManager()->getTag(0x9F06, true);
	LOGF_TRACE("F06 = %s", F06.c_str());
	td->setTextVar("F06", F06);

	F50 = context->getEmvManager()->getTag(0x50, true);
	LOGF_TRACE("F50 = %s", F50.c_str());
	td->setTextVar("F50", F50);

	F27 = context->getEmvManager()->getTag(0x9F27, true);
	LOGF_TRACE("F27 = %s", F27.c_str());
	td->setTextVar("F27", F27);

  /* if ((F27 & 0x07) == 0x01)		//Service not allowed
   {
	   vdPromptManager(OFFLINE_NOTALLOWED);
	}*/

	F26 = context->getEmvManager()->getTag(0x9F26, true);
	LOGF_TRACE("F26 = %s", F26.c_str());
	td->setTextVar("F26", F26);

	TSI = context->getEmvManager()->getTag(0x9B, true);
	LOGF_TRACE("TSI = %s", TSI.c_str());
	td->setTextVar("TSI",TSI);

	switch(td->emvTrxStatus){
		case TransactionData::TRX_STATUS_UNDEF:
			IAC = context->getEmvManager()->getTag(0x9F0D, true);
			break;
		case TransactionData::TRX_STATUS_APPROVED_OFFLINE:
			IAC = context->getEmvManager()->getTag(0x9F0E, true);
			break;
		case TransactionData::TRX_STATUS_GO_ONLINE:
			IAC = context->getEmvManager()->getTag(0x9F0F, true);
			break;
	}
	td->setTextVar("IAC", IAC.c_str());
	LOGF_TRACE("IAC = %s", IAC.c_str());

	//TACs default + denail + online
	TAC = context->getEmvManager()->getTag(0xDF23, true) +
		  context->getEmvManager()->getTag(0xDF21, true) +
		  context->getEmvManager()->getTag(0xDF22, true);

	LOGF_TRACE("TAC = %s", TAC.c_str());

	td->setTextVar("TAC", TAC.c_str());
	td->setTextVar("card_name" , context->getEmvManager()->getTag(0x5F20, true).c_str());

	return SUCCESS;
}

void CambioDeMoneda(std::string &input, std::string spais, std::string smoneda)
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


bool valida_Bin(core::Context *context, std::string binCurrent, std::string str2Compare)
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


/*
bool isBin_MC(core::Context *context, std::string binCurrent) {
	return valida_Bin(context, binCurrent, "MASTERCARD");
}

bool isBin_Visa(core::Context *context, std::string binCurrent) {
	return valida_Bin(context, binCurrent, "VISA");
}
*/
