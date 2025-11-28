// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskReadMagCard.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "TaskAskLast4.h"
#include "TaskAskCVV2.h"
#include "TaskLoadCardRelatedInfo.h"
#include "../TransactionData.h"
#include "../VSApplication.h"
#include <sysinfo/sysinfo.h>


TaskReadMagCard::~TaskReadMagCard() {}


TaskReadMagCard::TASK_RESULT TaskReadMagCard::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	this->context = context;
	TASK_RESULT result;
	int volume = VSApplication::instance()->getBeepVolume();
	int ret_val = -1;  // PGC BACKLIGHT 10Nov21

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21	

	if(td->entryMode!=td->ENTRY_MODE_MSR) return(SUCCESS);

	result = this->getMSRData();
	if(result!=SUCCESS){
		td->setIntVar("codeStatus",0x07);
		return result;
	}

	if((td->card_svc[0]=='2' || td->card_svc[0]=='6') && !td->fallBackEnabled) {
		td->entryMode = td->ENTRY_MODE_FORCE_CHIP;
		vfisysinfo::sysBeepError(volume);
		this->setJumpToTask("PresentCard");
	}

	td->setIntVar("codeStatus", 0x00);
	return SUCCESS;
}



TaskReadMagCard::TASK_RESULT TaskReadMagCard::getMSRData() {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	MSR_TrackData tracks;
	MSR_DecodedData decodedTracks;
	int result;
	int i;
	std::string temp;

	result = MSR_GetData(0, &tracks, &decodedTracks);
	//MSR_Deactivate();

	LOGF_TRACE("GETMSRDATA = %d", result);

	if(result!=MSR_OK) return FAILURE;

	LOGF_TRACE("TRACK2 = %s", decodedTracks.t2.pan);
	td->setTextVar("track2" ,  decodedTracks.t2.pan);
	LOGF_TRACE("EXPDATE = %s", decodedTracks.t2.exp_date);

	if(!decodedTracks.t2.valid) return FAILURE;
	strcpy(td->card_pan, decodedTracks.t2.pan);
	strcpy(td->card_exp_date, decodedTracks.t2.exp_date);
	strcpy(td->card_svc, decodedTracks.t2.service_code);

	// remove track 2 sentinel and separators
	temp = tracks.t2.data;
	i = temp.find(';');
	if(i!=std::string::npos) temp.replace(i, 1, "");
	i = temp.find('?');
	if(i!=std::string::npos) temp.replace(i, temp.size()-i, "");
	i = temp.find('=');
	if(i!=std::string::npos) temp.replace(i, 1, "D");


	strcpy(td->card_track2, temp.c_str());
	LOGF_TRACE("TRACK2 - td = %s", td->card_track2);

	if(decodedTracks.t1.valid) {
		strcpy(td->card_name, decodedTracks.t1.name);
		LOGF_TRACE("CARD NAME = %s", td->card_name);
		td->setTextVar("card_name" ,  td->card_name);
	}

	td->setTextVar("nroCard",td->card_pan);

	return SUCCESS;
}


