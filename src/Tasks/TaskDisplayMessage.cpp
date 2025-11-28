/*
 * TaskDisplayMessage.cpp
 *
 *  Created on:
 *      Author:
 */

// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskDisplayMessage.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/AlertViewTimeOut.h"
#include "../UI/BrandingImageView.h"
#include "../Utils/Converter.h"
#include "../Utils/Utils.h"
#include "../VSApplication.h"

#define bit0                  "00"
#define bit1                  "01"
#define bit2                  "10"
#define bit3                  "11"

TaskDisplayMessage::~TaskDisplayMessage() { }

TaskDisplayMessage::TASK_RESULT TaskDisplayMessage::execute(core::Context *context) {
	
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

	LOGF_TRACE("Line %d, *** Video Aprobado *******", __LINE__);
	LOGF_TRACE("TAG 5A: %s", td->card_pan);

	BrandingImageView view;

	//AlertViewTimeOut view;

	int volume = VSApplication::instance()->getBeepVolume();
	int volume_low = volume*3/4;
	bool show_video=true;


	std::string message;
	std::string bit;
	int tout;
	bool status;

	td->goToHomeDSP = false;

	view.setBodyTitle("VISANET");
	//view.setHeaderTitle("VISANET");

	bit = td->getTextVar("DSP_BIT");
	tout = td->getIntVar("DSP_TOUT");
	message = td->getTextVar("DSP_MESSAGE");
	status = validateMessage(message, bit, tout);

	if (status) {

		td->setTextVar("DSP_RESPONSE", Converter::DecimalToHex(Converter::HexToBit("00").to_ulong()));

		view.setTimeOut(tout);
		view.setBodyMessage(Utils::convertToUTF8(message.c_str()));
		//view.setBodyTitle(Utils::convertToUTF8(message.c_str()));
		
		/*
		switch(td->card_pan[0]){
			
			case '4':
			view.setVideo("ezgif.com-gif-maker.avi");
			break;
			
			case '5':
			view.setVideo("BrandingMcImage.avi");
			break;
			
			default:
			view.setVideo("");
		
			
		}
		*/
		std::string binAux="      ";
		for (int ii=0 ; ii < 6 ; ii++) { binAux[ii] = td->card_pan[ii]; } 
	//	binAux[6] = 0x00;
	//	LOGF_TRACE("binAux: %s", binAux);
		std::string binCurrent="";
	//-	binCurrent = binAux;
	//	LOGF_TRACE("binCurrent: %s", binCurrent->c_str());
		binCurrent = getVideoName(context, binAux);
	//	LOGF_TRACE("binCurrent: %s", binCurrent->c_str());
		if (binCurrent.length() > 0) {
			view.setVideo(binCurrent);
		}

		td->goToHomeDSP = (bit == bit0 || bit == bit3);
		if(bit != bit0){
			vfisysinfo::sysBeepNormal((bit == bit1 || bit == bit3) ? volume : volume_low);
		}
		LOGF_TRACE("HOLA");
		
		if(binCurrent.compare("no_video") != 0){
			view.show();
		}
		
		//view.show(AlertViewTimeOut::TYPE_NONE);

	}
	else {
		td->setTextVar("DSP_RESPONSE", Converter::DecimalToHex(Converter::HexToBit("01").to_ulong()));
	}

	return SUCCESS;
}

bool TaskDisplayMessage::validateMessage(std::string message, std::string bit, int tout){

	bool goodFormat = true;

	if ((message.size()>40)||(tout<=0)) goodFormat = false;

	if (bit != bit0 && bit != bit1 && bit != bit2 && bit != bit3) goodFormat = false;

	return goodFormat;

}

std::string TaskDisplayMessage::getVideoName(core::Context *context, std::string binCurrent)
{
	
	
	core::Database* db;
	core::Table *table=NULL;

	std::string strResult = "";
/*
	switch(binCurrent.at(0)) {
			
		case '4':
		strResult = "ezgif.com-gif-maker.avi";
		break;
			
		case '5':
		strResult = "BrandingMcImage.avi";
		break;
			
		}
*/

	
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
		if (varName.compare("VISA") == 0) {
			strResult = "Visa.avi";
		}
		else if (varName.compare("MASTERCARD") == 0) {
			strResult = "Mastercard.mp4";
		}else{
			
			strResult = "no_video";
		}
		
		LOGF_TRACE("strResult: %s", strResult.c_str());
		
		
			

		
	}
	LOGF_TRACE("RETURN strResult: %s", strResult.c_str());
	return strResult;
	
}
