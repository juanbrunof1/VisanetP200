// related header --------------------------------------------------------------------------------------
#include "EMVManager.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <unistd.h>
// other libs headers ----------------------------------------------------------------------------------
#include <emv/btlv.h>
#include <emv/e2e_emv_ct_serialize.h>
#include <emv/emv_ct_interface.h>
#include <log/liblog.h>
//#include <vault/pinentry.h>
// project headers -------------------------------------------------------------------------------------
#include "../utils/utils.h"
#include "../ui/pininputview.h"
#include <sysinfo/sysinfo.h>



using namespace core;

EMVManager::EMVManager() {
	this->emvAppSelection_CB = NULL;
	this->pinParams = NULL;
}

EMVManager::~EMVManager() {
	if(this->pinParams) delete this->pinParams;
}

/**
 *
 * @param secMgr Required for PIN Online calculation
 * @return
 */
EMVManager::EMV_RESULT EMVManager::init(SecurityManager* secMgr) {
	int numberOfAIDs = 10;
	int result;
	result = EMV_CT_Init_Framework(numberOfAIDs, (EMV_CT_CALLBACK_FnT)&this->emvCallback, (void*)this, EMV_CT_INIT_OPT_TRACE);
	if(result!=EMV_ADK_OK) {
		LOGF_TRACE("EMV_CT_Init_Framework ERROR = %d", result);
		return FAILURE;
	}
	this->secMgrReference = secMgr;
	return SUCCESS;
}


/**
 * @brief Initializes card and sets initial params for the kernel.
 * @return
 */
EMVManager::EMV_RESULT EMVManager::startTransaction	(unsigned char trxType, std::string trxDate, std::string trxTime, std::string trxSeqNbr) {
	unsigned char ATR[40] = { 0 };
    unsigned long ATR_length = 0;

    this->tags.clear();
    memset(this->TVR, 0, sizeof(this->TVR));
    this->encryptedPinBlock = "";

	if (EMV_CT_SmartDetect(0) != EMV_ADK_SMART_STATUS_OK) {
		//TODO : Set error description
		return FAILURE;
	}

	if (EMV_CT_SmartReset(0, ATR, &ATR_length)!=EMV_ADK_SMART_STATUS_OK) {
		//TODO : Set error description
		return FAILURE;
	}

	this->setupInitialConfig();

	this->emvStartData.TransType = trxType;
   	while(trxSeqNbr.size()<8) trxSeqNbr.insert((size_t)0, 8-trxSeqNbr.size(), '0');

   	LOGF_TRACE("TRX SEQ NBR = %s   TRXTYPE = %d", trxSeqNbr.c_str(), trxType);
   	utils::convertASCII2BCD(trxSeqNbr, this->emvStartData.TXN_Data.TransCount);
    utils::convertASCII2BCD(trxDate, this->emvStartData.TXN_Data.Date);
   	utils::convertASCII2BCD(trxTime, this->emvStartData.TXN_Data.Time);



    return SUCCESS;
}

/**
 *
 * @return
 */
EMVManager::EMV_RESULT EMVManager::selectApplication() {
	int i;
	EMV_RESULT result=SUCCESS;
	EMV_CT_SELECTRES_TYPE emvSelectRes;
	EMV_ADK_INFO emvResult;


    this->emvStartData.InitTXN_Buildlist = BUILD_NEW;
	this->emvStartData.TxnSteps[0] = RETURN_CANDIDATE_LIST;
	this->emvStartData.TxnSteps[1] = 0; //RETURN_CAND_LIST_PREPROC;
	this->emvStartData.TxnSteps[2] = MS_RETURN_CALLBACKS;
	this->emvStartData.Info_Included_Data[2] |=  INPUT_SEL_TXN_STEPS;

	memset(&emvSelectRes, 0, sizeof(EMV_CT_SELECTRES_TYPE));

	do {
		emvResult = EMV_CT_StartTransaction(&this->emvStartData, &emvSelectRes);
		LOGF_TRACE("EMV_CT_StartTransaction = %d", emvResult);
		this->emvStartData.InitTXN_Buildlist = REUSE_LIST_REMOVE_AID;
		this->emvStartData.Info_Included_Data[0] |=  INPUT_SEL_BUILDLIST;
	} while(emvResult == EMV_ADK_BADAPP);


	result = this->obtainResult(emvResult);
	if(result!=SUCCESS) return result;


	std::vector<std::string> labels;
	char oneLabel[16+1];

	for(i=0; i<EMV_CT_COMMON_CANDS; i++) {
		LOGF_TRACE("APP NAME = %s  AIDLEN = %d", emvSelectRes.T_BF04_Candidates[i].name, emvSelectRes.T_BF04_Candidates[i].candidate.aidlen);
		if(emvSelectRes.T_BF04_Candidates[i].candidate.aidlen==0) break;
		if(!strlen((char*)emvSelectRes.T_BF04_Candidates[i].name)) break;
		memset(oneLabel, 0, sizeof(oneLabel));
		strcpy(oneLabel, (char*)emvSelectRes.T_BF04_Candidates[i].name);
		labels.push_back(oneLabel);
	}

	if(labels.size()==0) return FAILURE;
	if(labels.size()==1) return SUCCESS;

	i = this->emvAppSelection_CB(&labels);
	if(i>0) {
		this->emvStartData.InitTXN_Buildlist = ((unsigned char)(i-1)| 0xF0);
		this->emvStartData.Info_Included_Data[0] |=  INPUT_SEL_BUILDLIST;
	}
	else {
		this->emvStartData.TxnSteps[2] |= MS_ABORT_TXN;
		EMV_CT_StartTransaction(&this->emvStartData, &emvSelectRes);
		return CANCEL;
	}

	emvResult = EMV_CT_StartTransaction(&this->emvStartData, &emvSelectRes);
	LOGF_TRACE("EMV_CT_StartTransaction2 = %d", emvResult);
	result = this->obtainResult(emvResult);

	return result;

}




EMVManager::EMV_RESULT EMVManager::waitForCardInsertion(unsigned long tout) {
	unsigned long start = utils::getTickCount();
	while(1) {
		if(EMV_CT_SmartDetect(0)==EMV_ADK_SMART_STATUS_OK) return SUCCESS;
		if(utils::getTickCount()>start+tout) break;
		   usleep(200);
	}
	return FAILURE;
}


//If tout is 0, function will wait until card is removed
EMVManager::EMV_RESULT EMVManager::waitForCardRemoval(unsigned long tout) {
	unsigned long start = utils::getTickCount();
	while(1) {
		if(EMV_CT_SmartDetect(0)!=EMV_ADK_SMART_STATUS_OK) return SUCCESS;
		if(tout!=0){
			if(utils::getTickCount()>start+tout) break;
		}
		    usleep(200);
	}
	return SUCCESS;
}

bool EMVManager::isCardInserted() {
	unsigned char res;
	res = EMV_CT_SmartDetect(0);
	if(res==EMV_ADK_SMART_STATUS_OK) return true;
	return false;
}



//NOT USED IN REENTRANCE MODE
void EMVManager::emvCallback(unsigned char *pucSend, unsigned short sSendSize, unsigned char *pucReceive, unsigned short *psReceiveSize, void* externalData) {

	//EMVManager* thisObject = static_cast<EMVManager*>(externalData);

	  struct BTLVNode *node = NULL;
	  int tag = 0;
	  unsigned char init = 0;
	  struct BTLVNode xBtlv;

	  vBTLVInit(&xBtlv,NULL);
	  if((iBTLVImport(&xBtlv, pucSend, sSendSize, NULL, NULL)!=0)||((node=pxBTLVFindTag(&xBtlv, pcBTLVTagStr(TAG_F0_EMV_TEMPLATE)))==NULL)||((node = pxBTLVGetChild(node, 0))==NULL)){// import TLV stream
	    init = 1; // import of message failed or message contains no F0-tag
	  }
	  if(init == 0)
	  {
	    sscanf(node->tcName, "%X", &tag);
	    switch(tag)
	    {
	    	case TAG_BF7F_CBK_TRACE:{ 					//Trace callback. This option happens when EMV_CT_INIT_OPT_TRACE or EMV_CT_INIT_OPT_TRACE are enabled during the Framework Init.
	    		struct BTLVNode *x = NULL;
	   		    char *str = NULL;

				if ((x = pxBTLVFindTag(node, pcBTLVTagStr(TAG_TRACE))) != NULL){ // TAG_TRACE
					str = (char*) malloc(x->uSize + 1);
					if (str){
						memcpy(str, x->pucData, x->uSize);
						str[x->uSize] = 0x00;
						//LOGF_TRACE("----------EMV ADK: %s", str);
						free(str);
					}
				}
				init=1;
				break;
	    	}

			default:
				LOGF_TRACE("----------Callback [%X] not defined!!!. Call back logic should be added", tag);
				goto End;
		}

	}


	if((*psReceiveSize = iBTLVExport(&xBtlv, pucReceive, *psReceiveSize)) <= 0) {
		goto End;
	}

	vBTLVClear(&xBtlv);
	return;


End:

	LOGF_TRACE("ERROR EMV CALLBACK");
	vBTLVClear(&xBtlv);

	if(pucReceive != NULL && *psReceiveSize >= 2) {
		memcpy(pucReceive, "\xF0\x00", 2);
		*psReceiveSize = 2;
	}

	return;

}

void EMVManager::setAppSelection_CB(EmvAppSelection_CB cb) {
	this->emvAppSelection_CB = cb;
}


/**
 *
 * @param trxAmount
 * @param curCode
 * @param curExponent
 * @return
 */
EMVManager::EMV_RESULT EMVManager::continueOffline(std::string trxAmount, std::string trxCashback, std::string curCode, size_t curExponent) {
	EMV_CT_TRANSRES_TYPE emvTransResCT;
	EMV_ADK_INFO result;
	EMV_CT_TRANSAC_TYPE emvTransType;
	unsigned char tlvBuffer[100];
	size_t tlvLen;
	EMV_RESULT pinResult;

   	char temp[10];
   	std::string strTemp;

	memset(&emvTransType, 0, sizeof(emvTransType));


	while(trxAmount.size()<12) trxAmount.insert((size_t)0, 12-trxAmount.size(), '0');
	utils::convertASCII2Hex("9F0206"+trxAmount, tlvBuffer, &tlvLen);
	LOGAPI_HEXDUMP_RAW_TRACE(tlvBuffer, tlvLen);
	result = EMV_CT_updateTxnTags(EMV_ADK_UPDATETAGS_ERROR_ON_NOT_ALLOWED_TAG, tlvBuffer, tlvLen);

	while(trxCashback.size()<12) trxCashback.insert((size_t)0, 12-trxCashback.size(), '0');
	utils::convertASCII2Hex("9F0306"+trxCashback, tlvBuffer, &tlvLen);
	LOGAPI_HEXDUMP_RAW_TRACE(tlvBuffer, tlvLen);
	result = EMV_CT_updateTxnTags(EMV_ADK_UPDATETAGS_ERROR_ON_NOT_ALLOWED_TAG, tlvBuffer, tlvLen);

	while(curCode.size()<4) curCode.insert((size_t)0, 4-curCode.size(), '0');
	utils::convertASCII2Hex("5F2A02"+curCode, tlvBuffer, &tlvLen);
	result = EMV_CT_updateTxnTags(EMV_ADK_UPDATETAGS_ERROR_ON_NOT_ALLOWED_TAG, tlvBuffer, tlvLen);

	emvTransType.TxnSteps[0] = /*RETURN_AFTER_READ_RECORD |*/ RETURN_AFTER_DATA_AUTH | RETURN_FOR_CVM_FINISH | RETURN_FOR_CVM_PROCESS | RETURN_AFTER_RISK_MANGEMENT;
	emvTransType.TxnSteps[1] = 0;
	emvTransType.TxnSteps[2] |= MS_RETURN_CALLBACKS;
	emvTransType.Info_Included_Data[0] |= INPUT_OFL_TXN_STEPS;



	do {
		result = EMV_CT_ContinueOffline(&emvTransType, &emvTransResCT);
		LOGF_TRACE("EMV_CT_ContinueOffline2 = %d", result);

		switch(result) {
			case EMV_ADK_APP_REQ_DATAAUTH:
				break;

			case EMV_ADK_APP_REQ_CVM_END:
				break;

			case EMV_ADK_APP_REQ_RISK_MAN:
				break;

			case EMV_ADK_APP_REQ_ONL_PIN:
				pinResult = this->enterOnlinePIN();
			    if(pinResult==PINBYPASS) {
			    	emvTransType.TxnSteps[2] |= MS_PIN_BYPASS;
			    	emvTransType.Info_Included_Data[0] |= INPUT_OFL_TXN_STEPS;
			    }
				if(pinResult!=SUCCESS) return pinResult;
				break;

			case EMV_ADK_APP_REQ_CUST_CVM:
				//Not supported.
				return FAILURE;

			case EMV_ADK_APP_REQ_OFL_PIN:
			case EMV_ADK_APP_REQ_PLAIN_PIN:
				pinResult = this->enterOfflinePIN();
			    if(pinResult==PINBYPASS) {
			    	emvTransType.TxnSteps[2] |= MS_PIN_BYPASS;
			    	emvTransType.Info_Included_Data[0] |= INPUT_OFL_TXN_STEPS;
			    }
				if(pinResult!=SUCCESS) return pinResult;
				break;
		}

	} while(result>=EMV_ADK_APP_REQ_START && result<=EMV_ADK_APP_REQ_END);

    memcpy(this->TVR, emvTransResCT.T_95_TVR, 5);


    LOGAPI_HEXDUMP_RAW_TRACE(emvTransResCT.T_95_TVR, 5);

    this->tags[0x95] = "9505" + utils::convertHexToASCII(emvTransResCT.T_95_TVR, 5);
    this->tags[0x9F03] = "9F0306" + utils::convertHexToASCII(emvTransResCT.T_9F03_TXNAdditionalAmount, 6);
	




	// jbf 20210327
	sprintf(temp, "%02x", emvTransResCT.T_84_DFName.aidlen);
	strTemp = temp;
	this->tags[0x84] = "84" + strTemp + utils::convertHexToASCII(emvTransResCT.T_84_DFName.AID, emvTransResCT.T_84_DFName.aidlen);
	LOGF_TRACE("Tag 84 DFName= %s", (this->tags[0x84]).c_str());





	switch(result){
		case EMV_ADK_ARQC:
			return GO_ONLINE;

		case EMV_ADK_TC:
			return APPROVED_OFFLINE;

		case EMV_ADK_FALLBACK:
			return FALLBACK;

		case EMV_ADK_AAC:
			return DECLINED;

		case EMV_ADK_AAR:
		case EMV_ADK_ABORT:
		case EMV_ADK_INTERNAL:
		case EMV_ADK_PARAM:
		case EMV_ADK_CARDERR:
		case EMV_ADK_CVM:
		case EMV_ADK_CARDERR_FORMAT:
		default:
			return FAILURE;
	}

}



EMVManager::EMV_RESULT EMVManager::continueOnLine (std::string hostRespCode, std::string hostAuthCode,
												   std::string tag91, std::string script71, std::string script72) {
	EMV_ADK_INFO result;
	EMV_CT_HOST_TYPE hostResponseData;
	EMV_CT_TRANSRES_TYPE cardResponse;
	char charSize[3] = { 0 };
	std::string fullData;
	size_t authDataLen = 0;
	size_t script71len = 0;
	size_t script72len = 0;
	char script71hex[128] = { 0 };
	char script72hex[128] = { 0 };
	static unsigned char ucAuth_Data[64]; 			// length depends on the local host prot maximum length for this data package

	LOGF_TRACE("continueOnLine ");

	memset(&hostResponseData, 0, sizeof(hostResponseData));
	memset(&cardResponse, 0, sizeof(cardResponse));

	if (script71.size()) {
		sprintf(charSize, "%02x", (script71.size()) / 2);
		fullData = "71";
		fullData.append(charSize);
		fullData += script71.c_str();
		hostResponseData.LenScriptCrit = fullData.size() / 2;
		core::utils::convertASCII2Hex(fullData, (unsigned char *) script71hex, &script71len);
		LOGF_TRACE("71 hexa=%02x %02x %02x %02x %02x %02x %02x ",
		script71hex[0], script71hex[1], script71hex[2], script71hex[3],
		script71hex[4], script71hex[5], script71hex[6]);
		LOGF_TRACE("hostResponseData.LenScriptCrit=%d",hostResponseData.LenScriptCrit);
		hostResponseData.ScriptCritData = (unsigned char *) script71hex;
		hostResponseData.Info_Included_Data[0] |= INPUT_ONL_SCRIPTCRIT ;
	}
	else {
		hostResponseData.LenScriptCrit = 0;
		hostResponseData.ScriptCritData = NULL;
	}

	fullData = "";

	if(script72.size()) {
		sprintf(charSize, "%02x", (script72.size()) / 2);
		fullData = "72";
		fullData.append(charSize);
		fullData += script72.c_str();
		hostResponseData.LenScriptUnCrit = fullData.size() / 2;
		core::utils::convertASCII2Hex(fullData, (unsigned char *) script72hex, &script72len);
		LOGF_TRACE("72 hexa=%02x %02x %02x %02x %02x %02x %02x ",
		script72hex[0], script72hex[1], script72hex[2], script72hex[3],
		script72hex[4], script72hex[5], script72hex[6]);
		LOGF_TRACE("hostResponseData.LenScriptUnCrit=%d",hostResponseData.LenScriptUnCrit);
		hostResponseData.ScriptUnCritData = (unsigned char *) script72hex;
		hostResponseData.Info_Included_Data[0] |= INPUT_ONL_SCRIPTUNCRIT ;
	}
	else {
		hostResponseData.LenScriptUnCrit = 0;
		hostResponseData.ScriptUnCritData = NULL;
	}

	fullData = "";

	if (tag91.size()) {
		sprintf(charSize, "%02x", (tag91.size()) / 2);
		fullData = "91";
		fullData.append(charSize);
		fullData += tag91.c_str();
		hostResponseData.LenAuth = fullData.size() / 2;
		core::utils::convertASCII2Hex(fullData, ucAuth_Data, &authDataLen);
		hostResponseData.AuthData = ucAuth_Data;
		hostResponseData.Info_Included_Data[0] |= INPUT_ONL_AUTHDATA ;

		LOGF_TRACE("91 hexa=%02x %02x %02x %02x %02x %02x %02x ",
		ucAuth_Data[0], ucAuth_Data[1], ucAuth_Data[2], ucAuth_Data[3],
		ucAuth_Data[4], ucAuth_Data[5], ucAuth_Data[6]);
		LOGF_TRACE("hostResponseData.LenAuthData=%d",hostResponseData.LenAuth);
	}
	else {
		hostResponseData.LenAuth = 0;
		hostResponseData.AuthData = NULL;
	}

	hostResponseData.OnlineResult = 1;
	memcpy(hostResponseData.AuthResp, hostRespCode.c_str(), 2);

	memcpy(hostResponseData.AuthorizationCode, hostAuthCode.c_str(), 6);
	hostResponseData.Info_Included_Data[0] |= (INPUT_ONL_ONLINE_RESP | INPUT_ONL_ONLINE_AC | INPUT_ONL_AUTHCODE);
/*
	if(hostAuthCode.compare("00")){
		sprintf(temp,"%02x", TAG_DF57_AC_ADD_OK);
		hostResponseData.Info_Included_Data[1] |= INPUT_ONL_ARC_POSITIVE;
		memcpy(hostResponseData.AuthResp_Positive, temp, 2);
	}
*/
	result = EMV_CT_ContinueOnline(&hostResponseData, &cardResponse);

	LOGF_TRACE("cardResponse.T_95_TVR= %02x %02x %02x %02x %02x",
		cardResponse.T_95_TVR[0], cardResponse.T_95_TVR[1],
		cardResponse.T_95_TVR[2], cardResponse.T_95_TVR[3],
		cardResponse.T_95_TVR[4]);
	LOGF_TRACE("cardResponse.T_9B_TSI= %02x %02x", cardResponse.T_9B_TSI[0],
		cardResponse.T_9B_TSI[1]);

	LOGF_TRACE("cardResponse.T_5F34_PANSequenceNo= %02x", cardResponse.T_5F34_PANSequenceNo[0]);

	//Se guardan estos tags en el map porque para imprimir en el ticket tienen que venir con los cambios que realiza la tarjeta

    this->tags[0x95] = "9505" + utils::convertHexToASCII(cardResponse.T_95_TVR,5);
    this->tags[0x9B] = "9B02" + utils::convertHexToASCII(cardResponse.T_9B_TSI,2);
    if(cardResponse.T_5F34_PANSequenceNo[0] & TRX_5F34_PAN_SEQ_NUMBER)
    	this->tags[0x5F34] = "5F3401" + utils::convertHexToASCII(cardResponse.T_5F34_PANSequenceNo,1);


	LOGF_TRACE("EMV_CT_ContinueOnline = %d ", result);

	switch (result) {
		case EMV_ADK_TC:
			return SUCCESS;
		case EMV_ADK_AAC:
			return DECLINED;
		case EMV_ADK_ABORT:
			return DECLINED;
	}

	return DECLINED;
}


std::string EMVManager::getPAN() {
	return this->PAN;
}

std::string EMVManager::getExpDate() {
	return this->expDate;
}

std::string EMVManager::getTrack2() {
	return this->track2;
}


bool EMVManager::parseTrack2(unsigned char *buffer, size_t len) {
	std::string track2;
	size_t track2Len;
	size_t idx;
	size_t idx2;

	track2 = utils::convertHexToASCII(buffer, len);
	track2Len = track2.length();

	idx = track2.find('D');
	if(idx!=std::string::npos) track2[idx]='=';

	idx2 = track2.find('F');
	if(idx2!=std::string::npos) track2.replace(idx2, track2Len - idx2, "");

    if ((idx > 0) && (track2Len - idx) > 7) {
        this->PAN = track2.substr(0, idx);
        this->expDate = track2.substr(idx + 1, 4);
        this->track2 = track2;
        return true;
    }

	return false;
}


std::string EMVManager::getTag(unsigned long tagID, bool onlyValue) {
	unsigned char buffer[300];
	unsigned short len=0;
	int result;
	std::string tag;

	std::map<unsigned long, std::string>::iterator it = this->tags.find(tagID);
	if (it!= this->tags.end()){

		tag = it->second;

		if(!onlyValue) return tag;

		if(tagID>0xFF) {
			return tag.substr(6, tag.size()-6);
		}
		else {
			return tag.substr(4, tag.size()-4);
		}
	}else{
		result = EMV_CT_fetchTxnTags(EMV_ADK_FETCHTAGS_NO_EMPTY, &tagID, 1, buffer, sizeof(buffer), &len);
		if(result!=EMV_ADK_OK) {
			LOGF_TRACE("EMV_CT_fetchTxnTags = %d", result);
	    	return "";
	    }

		LOGF_TRACE("TAG LEN = %d", len);

	    if(len==0) {
	    	return "";
	    }

	    if(onlyValue) {
	    	if(tagID>0xFF) {
	    		len-=3;
	    		memmove(buffer, &buffer[3],len);
	    	}
	    	else {
	    		len-=2;
	    		memmove(buffer, &buffer[2],len);
	    	}

	    }

	    return utils::convertHexToASCII(buffer, len);
	}

}


EMVManager::EMV_RESULT EMVManager::setupInitialConfig() {

	memset(&this->emvStartData, 0, sizeof(this->emvStartData));

	this->emvStartData.InitTXN_Buildlist = BUILD_NEW;
	this->emvStartData.Info_Included_Data[0] |= INPUT_SEL_BUILDLIST;

	this->emvStartData.Info_Included_Data[0] |=  INPUT_SEL_TTYPE;


	this->emvStartData.SEL_Data.No_DirectorySelect = 0;
	this->emvStartData.Info_Included_Data[1] |=  INPUT_SEL_NO_PSE;

	this->emvStartData.SEL_Data.ucCardholderConfirmation = CARD_CONF_YES;
	this->emvStartData.Info_Included_Data[1] |=  INPUT_SEL_CARDCONF;

	this->emvStartData.SEL_Data.countDomesticChip = 0;
	this->emvStartData.SEL_Data.countFallbackMS = 0;


	this->emvStartData.Info_Included_Data[0] |=  INPUT_SEL_AMOUNT; 			// Will be informed later
	this->emvStartData.Info_Included_Data[2] |=  INPUT_SEL_CB_AMOUNT; 		// Will be informed later
	this->emvStartData.Info_Included_Data[2] |=  INPUT_SEL_TXN_COUNTER; 		// Will be informed later

	this->emvStartData.TXN_Data.Force_Online = 0;
	this->emvStartData.TXN_Data.Force_Acceptance = 0;
	this->emvStartData.TXN_Data.Online_Switch = 0;
	this->emvStartData.Info_Included_Data[1] |=  INPUT_SEL_FORCE_ONLINE | INPUT_SEL_FORCE_ACCEPT | INPUT_SEL_ONLINE_SWITCH; //raise the flags

	this->emvStartData.TxnOptions[0] |= 0; //EMV_CT_SELOP_CBCK_APPLI_SEL | EMV_CT_SELOP_CBCK_DOMESTIC_APPS | EMV_CT_NO_LONGEST_AID_MATCH;
	this->emvStartData.TxnOptions[1] |= 0; //EMV_CT_TRXOP_AMOUNT_CONF | EMV_CT_TRXOP_MULTIPLE_RANDOM_NUMBERS;
	this->emvStartData.TxnOptions[1] |= 0; //EMV_CT_TRXOP_PIN_BYPASS_NO_SUBSEQUENT;
	this->emvStartData.TxnOptions[2] |= 0; //EMV_CT_TRXOP_LOCAL_CHCK_CALLBACK;
	this->emvStartData.TxnOptions[4] |= 0; //0x40; 	//EMV_CT_CUST_APPLI_SELECTION_PERFORMED;
	this->emvStartData.Info_Included_Data[1] |=  INPUT_SEL_TXN_OPTIONS;

	this->emvStartData.Info_Included_Data[0] |=  INPUT_SEL_TIME | INPUT_SEL_DATE;


	return SUCCESS;
}


/**
 *
 * @return
 */
EMVManager::EMV_RESULT EMVManager::readApplicationData() {
	EMV_ADK_INFO emvResult;
	EMV_CT_TRANSAC_TYPE emvTransType;
	EMV_CT_TRANSRES_TYPE emvTransResCT;
    EMV_RESULT result;
    //unsigned char currentDate[3];


	// Read app data ----------------------------------------------------------------------------

	memset(&emvTransResCT, 0, sizeof(emvTransResCT));
	memcpy(&emvTransType.TXN_Data, &this->emvStartData.TXN_Data, sizeof(this->emvStartData.TXN_Data));

    emvTransType.TxnSteps[0] = RETURN_AFTER_READ_RECORD;
    emvTransType.TxnSteps[1] = 0;
    emvTransType.TxnSteps[2] = MS_RETURN_CALLBACKS;
    emvTransType.Info_Included_Data[0] |= INPUT_OFL_TXN_STEPS;

    emvResult = EMV_CT_ContinueOffline(&emvTransType, &emvTransResCT);
    LOGF_TRACE("EMV_CT_ContinueOffline = %d", emvResult);



    if(emvResult==EMV_ADK_APP_REQ_READREC) {

    	if(!this->parseTrack2(emvTransResCT.T_57_DataTrack2.tr2data, (size_t)(emvTransResCT.T_57_DataTrack2.tr2len))) return FAILURE;

		/* TODO: Check if necessary
		utils::convertASCII2BCD( utils::getDate("YYMMDD"), currentDate);
		LOGF_TRACE("TAG5F24");
		LOGAPI_HEXDUMP_RAW_TRACE(emvTransResCT.T_5F24_AppExpDate, 3);
		if(memcmp((char*)emvTransResCT.T_5F24_AppExpDate, (char*)currentDate, 3)<=0) return DECLINED;
		*/
    	return SUCCESS;
    }

    result = this->obtainResult(emvResult);
    return result;

}


EMVManager::EMV_RESULT EMVManager::obtainResult(EMV_ADK_INFO result) {
	EMV_RESULT newResult = SUCCESS;

	switch(result) {
		case EMV_ADK_FALLBACK:
			newResult = FALLBACK;
			break;

		case EMV_ADK_ABORT:
			newResult = FAILURE;
			break;

		case EMV_ADK_APP_BLOCKED:
		case EMV_ADK_CARD_BLOCKED:
			newResult = BLOCKED;
			break;

		case EMV_ADK_BADAPP:
			newResult = APP_BLOCKED;
			break;

		default:
			LOGF_TRACE("RESULT %d NOT MATCHED", result);
			break;
	}

	return newResult;

}

EMVManager::EMV_RESULT EMVManager::stopTransaction() {
	EMV_CT_SmartPowerOff(0);
	this->encryptedPinBlock = "";
	return SUCCESS;
}


EMVManager::EMV_RESULT EMVManager::enterOfflinePIN() {
    EMV_ADK_INFO emvResult;
    unsigned char pinResult[32];		//Manual says "2 bytes are written", however if defined as 2 bytes it crashes. Samples use 32 bytes.
    PINInputView view;
    PINInputView::VIEW_RESULT result;
	int ret_val = -1;  // PGC BACKLIGHT 10Nov21

    if(!this->pinParams) {
    	LOGF_TRACE("PINPARAMS NOT SET");
    	return FAILURE;
    }

    view.setHeaderTitle(this->pinParamMsg1);
    view.setBodyTitle(this->pinParamMsg2);
    view.setInputMaxLen((unsigned char)atoi(this->pinParamMaxLen.c_str()));
    view.setInputMinLen((unsigned char)atoi(this->pinParamMinLen.c_str()));

    //vfigui::uiSetBacklightConfig(0, const std::vector< UIBacklight > & level);
    vfigui::uiSetPropertyInt(vfigui::UI_PROP_PIN_BYPASS_KEY , (int) pinParams->ulBypassKey);
    //JRS POR EL MOMENTO NO SOPORTADOS EN HTML
    //view.setBodyMessage()
    //view.setInputMaskChar
    //view.setInputMask


/*
   uiSetPropertyInt(UI_PROP_PIN_ALGORITHM, (int) pinParams->ucPinAlgo);
   uiSetPropertyInt(UI_PROP_PASSWORD_CHAR, (int) pinParams->ulEchoChar);
   uiSetPropertyInt(UI_PROP_PIN_AUTO_ENTER, (int) pinParams->ucAutoEnter);
   uiSetPropertyInt(UI_PROP_PIN_BYPASS_KEY, (int) pinParams->ulBypassKey);
   uiSetPropertyInt(UI_PROP_PIN_CLEAR_ALL, (int) pinParams->ucClearAll);
   uiSetPropertyInt(UI_PROP_TIMEOUT, (int) pinParams->lTimeoutMs);

*/

   result = view.show();
    switch(result) {
    	case BaseView::CANCEL:
    		return CANCEL;
    	case BaseView::TIMEOUT:
    		return TIMEOUT;
    }

/*
    emvResult = EMV_CT_Enter_PIN_extended(this->pinParams);
    LOGF_TRACE("EMV_CT_Enter_PIN_extended = %d", emvResult);
    switch(emvResult) {
    	case EMV_CT_PIN_INPUT_ABORT:
    		return CANCEL;
    	case EMV_CT_PIN_INPUT_TIMEOUT:
    		return TIMEOUT;
    	case EMV_CT_PIN_INPUT_BYPASS:
    		return PINBYPASS;
    	case EMV_CT_PIN_INPUT_OKAY:
    		break;
    	default:
    		return FAILURE;
    }
*/

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 1); // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set  ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);  // PGC BACKLIGHT 10Nov21
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val); // PGC BACKLIGHT 10Nov21


    memset(pinResult, 0, sizeof(pinResult));
    emvResult = EMV_CT_Send_PIN_Offline(pinResult);
    LOGF_TRACE("EMV_CT_Send_PIN_Offline = %d", emvResult);
    LOGF_TRACE("pucPINResultData ASCII	    = %s", (char*)pinResult);
    LOGF_TRACE("pucPINResultData HEXX	    = %02x", pinResult);

    switch(emvResult) {
    	case EMV_ADK_SMART_STATUS_OK:
    		if(pinResult[0]==0x63) {
    			if(pinResult[1]==0xC1) {
        			this->pinParamMsg2 = this->pinParamWrongPinLastRetryMsg;
    			}
        		else {
        			this->pinParamMsg2 = this->pinParamWrongPinMsg;
        		}
    			this->pinParams->pcMsgAmount = (char*)this->pinParamMsg2.c_str();
    		}
    		break;
    	case EMV_CT_PIN_INPUT_BYPASS:
    		return PINBYPASS;
    	default:
    		return FAILURE;
     }

    return SUCCESS;
}

EMVManager::EMV_RESULT EMVManager::enterOnlinePIN() {
    SecurityManager::SECURITY_RESULT secResult;
	int pinType = core::SecurityManager::PIN_ENTRY_MANDATORY;


    if(!this->pinParams) {
    	LOGF_TRACE("PINPARAMS NOT SET");
    	return FAILURE;
    }

    if(this->pinParams->ulBypassKey!=0) pinType =  core::SecurityManager::PIN_ENTRY_OPTIONAL;

    this->secMgrReference->selectHost(1);

	secResult = this->secMgrReference->enterAndEncryptPIN(	this->pinParamHtmlTemplate,
															this->pinParamMsg1,
															this->pinParamMsg2,
															this->pinParamPAN,
															(SecurityManager::PIN_ENTRY_TYPE)pinType,
															atoi(this->pinParams->pcMinPinLen),
															atoi(this->pinParams->pcMaxPinLen),
															this->encryptedPinBlock);

	LOGF_TRACE("MSG1=%s MSG2=%s PINBLOCK = %s", this->pinParamMsg1.c_str(), this->pinParamMsg2.c_str(), this->encryptedPinBlock.c_str());

	switch(secResult) {
		case core::SecurityManager::PINBYPASS:
			return PINBYPASS;
		case core::SecurityManager::SUCCESS:
			break;
		case core::SecurityManager::CANCEL:
			return CANCEL;
		case core::SecurityManager::TIMEOUT:
			return TIMEOUT;
		case core::SecurityManager::FAILURE:
			return FAILURE;
	}

    return SUCCESS;
}

void EMVManager::setPinParams (	bool allowBypass, std::string htmlTemplate, unsigned long tout,
								unsigned char minLen, unsigned char maxLen,
								std::string msg1, std::string msg2, std::string wrongPinMsg, std::string wrongPinLastRetryMsg,
								std::string PAN) {

	const int PIN_BYPASS_KEY_CONFIRM = 13;
	char temp[3+1];

	if(this->pinParams) delete this->pinParams;

	this->pinParams = new EMV_CT_ENTER_PIN_STRUCT();
	memset(this->pinParams, 0, sizeof(EMV_CT_ENTER_PIN_STRUCT));

	if(allowBypass) {
		this->pinParams->ulBypassKey = PIN_BYPASS_KEY_CONFIRM;
	}

/*
    char res_path[512] = { 0 };
    vfigui::uiGetPropertyString(vfigui::UI_PROP_RESOURCE_PATH, res_path, sizeof(res_path));
    EMV_CT_SetResourceDir(res_path);
*/
	this->pinParamHtmlTemplate = htmlTemplate;
	this->pinParamHtmlTemplateFormatted = "@" + htmlTemplate;

	this->pinParams->pcHtml = (char*)this->pinParamHtmlTemplateFormatted.c_str();

	this->pinParams->ucPinAlgo = 0x0A;			//EMV_PIN = Present in vault/pinentry.h but just for VOS/VOS2. Didn't find it for EVO!

	this->pinParams->ulEchoChar = '#';

	this->pinParams->lTimeoutMs = tout;

	this->pinParamMsg1 = msg1;
	this->pinParams->pcMsgPIN = (char*)this->pinParamMsg1.c_str();

	this->pinParamMsg2 = msg2;
	this->pinParams->pcMsgAmount = (char*)this->pinParamMsg2.c_str();

	sprintf(temp, "%d", minLen);
    this->pinParamMinLen = temp;
    this->pinParams->pcMinPinLen = (char *)this->pinParamMinLen.c_str();

	sprintf(temp, "%d", maxLen);
	this->pinParamMaxLen = temp;
    this->pinParams->pcMaxPinLen = (char *)this->pinParamMaxLen.c_str();

    this->pinParamWrongPinMsg = wrongPinMsg;
    this->pinParamWrongPinLastRetryMsg = wrongPinLastRetryMsg;

    this->pinParamPAN = PAN;
}

std::string EMVManager::getEncryptedPinBlock() {
	return this->encryptedPinBlock;
}

