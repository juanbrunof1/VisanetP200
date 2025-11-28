// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskReadRawMagCard.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "TaskAskLast4.h"
#include "TaskAskCVV2.h"
#include "TaskLoadCardRelatedInfo.h"
#include "../TransactionData.h"
#include "../VSApplication.h"

TaskReadRawMagCard::~TaskReadRawMagCard() {}


TaskReadRawMagCard::TASK_RESULT TaskReadRawMagCard::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	this->context = context;
	TASK_RESULT result;
	int volume = VSApplication::instance()->getBeepVolume();

	if(td->entryMode!=td->ENTRY_MODE_MSR) return(SUCCESS);

	result = this->getMSRData();
	if(result!=SUCCESS){
		td->setIntVar("codeStatus",0x01);
		core::Error::setDescription(context->getDictionary()->getToken("err_invalid_card"));
		return result;
	}

	td->setIntVar("codeStatus", 0x00);
	return SUCCESS;
}



TaskReadRawMagCard::TASK_RESULT TaskReadRawMagCard::getMSRData() {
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

	LOGF_TRACE("T1: %s", tracks.t1.data);
	LOGF_TRACE("T2: %s", tracks.t2.data);
	LOGF_TRACE("T3: %s", tracks.t3.data);

	if(tracks.t1.status==0) {
		if(tracks.t1.data[0]=='%' && tracks.t1.data[1]=='B') {
			return FAILURE;
		}
	}

	if(tracks.t2.status==0) {
		if(tracks.t2.data[0]==';') {
			return FAILURE;
		}
	}

	char rawTracks[200];
	sprintf(rawTracks, "%s|%s|%s", tracks.t1.data, tracks.t2.data, tracks.t3.data);
	td->setTextVar("RAW_TRACKS", rawTracks);

#if 0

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
#endif
	return SUCCESS;
}


