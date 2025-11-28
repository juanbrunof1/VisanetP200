// related header --------------------------------------------------------------------------------------
#include "EMVCtlsManager.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <unistd.h>
// other libs headers ----------------------------------------------------------------------------------
#include <emv/btlv.h>
#include <emv/e2e_emv_ctls_serialize.h>

#include <emv/emv_ctls_interface.h>

#include <html/gui.h>
#include <log/liblog.h>
#include <tec/tec.h>
//#include <vault/pinentry.h>
// project headers -------------------------------------------------------------------------------------
#include "../utils/utils.h"


using namespace core;

EMVCtlsManager::EMVCtlsManager() {
//	this->emvAppSelection_CB = NULL;
//	this->pinParams = NULL;
}

EMVCtlsManager::~EMVCtlsManager() {
//	if(this->pinParams) delete this->pinParams;
}

void EMVCtlsManager::setDisplayText_CB(DisplayText_CB cb, void* thisObject) {
	this->displayText_CB = cb;
	this->displayText_CB_obj = thisObject;
}

void EMVCtlsManager::initializeLeds() {
	int result;
	int devWidth = 0;
	int ledWidth = 0;
	int ledHeight = 0;
	int ledStartX = 0;
	int ledStartY = 0;
	int ledPanelWidth = 0;
	int ledPanelHeight = 0;
    unsigned char colorOn[3] = {46, 204, 113};
    unsigned char colorOff[3] = {231, 76, 60};
	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_WIDTH, &devWidth);
	ledPanelWidth = devWidth;
	switch (ledPanelWidth) {
		case 240:
			ledWidth = ledStartY = ledPanelHeight = 36;
			ledHeight = 22;
			break;
		case 320:
			ledWidth = ledStartY = ledPanelHeight = 48;
			ledHeight = 30;
			break;
		case 800:
			ledWidth = ledStartY = ledPanelHeight = 120;
			ledHeight = 75;
			break;
		default:
			ledPanelWidth = 240;
			ledWidth = ledStartY = ledPanelHeight = 36;
			ledHeight = 22;
			break;
	}
	result = EMV_CTLS_LED_ConfigDesign(ledWidth, ledHeight, colorOff, colorOn, ledStartX, ledStartY, ledPanelWidth, ledPanelHeight);
    LOGF_TRACE("\n----------Init EMV CTLS Leds 0x%02X", result);
	EMV_CTLS_LED_SetMode(CONTACTLESS_LED_MODE_EMV);
	EMV_CTLS_LED(CONTACTLESS_LED_FIRST, CONTACTLESS_LED_ON);
	EMV_CTLS_ApplyConfiguration(CTLS_APPLY_CFG_ALL);
}

/**
 *
 * @param secMgr
 * @return
 */
EMVCtlsManager::EMV_RESULT EMVCtlsManager::init(SecurityManager* secMgr, std::string curLayout, std::string LEDsLayout) {
	int numberOfAIDs = 10;
	int result;
	EMV_CTLS_TERMDATA_TYPE 	pxTermData;
#ifdef _VRXEVO
	unsigned long options = EMV_CTLS_INIT_OPT_TRACE | EMV_CTLS_INIT_OPT_NEW_CFG_INTF | EMV_CTLS_INIT_OPT_AUTO_RETAP;
#else
	unsigned long options = EMV_CTLS_INIT_OPT_TRACE | EMV_CTLS_INIT_OPT_NEW_CFG_INTF | EMV_CTLS_INIT_OPT_AUTO_RETAP | EMV_CTLS_INIT_OPT_VFI_BUZZER_ADK ;
#endif

	unsigned long flagsResult;

	result = EMV_CTLS_Init_Framework(numberOfAIDs, NULL/*(EMV_CTLS_CALLBACK_FnT)&this->emvCallback*/, (void*)this, options, &flagsResult);
	if(result!=EMV_ADK_OK) {
		LOGF_TRACE("EMV_CTLS_Init_Framework ERROR = %d", result);
		return FAILURE;
	}
	LOGF_TRACE("FLAGS RESULT: %Lu",flagsResult);
	this->curLayout = curLayout;
	this->LEDsLayout = LEDsLayout;

	EMVCtlsManager::initializeLeds();
	EMV_CTLS_GetTermData(&pxTermData);
	pxTermData.BeepVolume = 0;
	EMV_CTLS_SetTermData(&pxTermData);

    LOGF_TRACE("CTLS APPLY APPS = %d",  EMV_CTLS_ApplyConfiguration(CTLS_APPLY_CFG_ALL) );

	return SUCCESS;
}





/**
 * @brief Initializes card and sets initial params for the kernel.
 * @return
 */
EMVCtlsManager::EMV_RESULT EMVCtlsManager::startTransaction	(unsigned char trxType, std::string trxDate, std::string trxTime,
															std::string trxSeqNbr, std::string trxAmount, std::string trxCashback, std::string curCode,
															unsigned char curExponent) {

	vfigui::uiLayout(this->LEDsLayout.c_str());
	EMVCtlsManager::initializeLeds();
	return this->setupInitialConfig(trxType, trxDate, trxTime, trxSeqNbr, trxAmount, trxCashback, curCode, curExponent);
}

void EMVCtlsManager::emvCallback(unsigned char *pucSend, unsigned short sSendSize, unsigned char *pucReceive, unsigned short *psReceiveSize, void* externalData) {
    struct BTLVNode x_btlv;
    struct BTLVNode *node = NULL;
    int tag = 0;
    unsigned char error = 0;
    vBTLVInit(&x_btlv, NULL);
    EMVCtlsManager* thisObject = (EMVCtlsManager*)externalData;

    // import TLV stream
    if ((iBTLVImport(&x_btlv, pucSend, sSendSize, NULL, NULL) != 0)
            || ((node = pxBTLVFindTag(&x_btlv, pcBTLVTagStr(0xF0))) == NULL)  // TAG_F0_EMV_TEMPLATE
    || ((node = pxBTLVGetChild(node, 0)) == NULL))
    {
        // import of message failed or message contains no F0-tag
        error = 1;
        DBGF_TRACE("TLV-import failed. EmvCTLSCallback: %02X %02X %02X %02X [%d]", pucSend[0], pucSend[1], pucSend[2], pucSend[3], sSendSize);
    }

    // answer to EMV ADK: as default we dont have any data
    if (psReceiveSize)
        *psReceiveSize = 0;

    if (!error)
    {
        sscanf(node->tcName, "%X", &tag);
        if (tag == TAG_BF7F_CTLS_CBK_TRACE)
        {
            struct BTLVNode *x = NULL;
            char *str = NULL;

            if ((x = pxBTLVFindTag(node, pcBTLVTagStr(TAG_TRACE))) != NULL)  // TAG_TRACE
            {
                str = (char*) malloc(x->uSize + 1);
                if (str)
                {
                    memcpy(str, x->pucData, x->uSize);
                    str[x->uSize] = 0x00;
                    LOGF_TRACE("EMV Reader: %s", str);
                    free(str);
                }
            }
        }
        else if (tag == TAG_BF15_CBK_CARD_TAPPED)
        {
            struct BTLVNode *x = NULL;
            if ((x = pxBTLVFindTag(node, pcBTLVTagStr(TAG_DF42_STATUS))) != NULL)
            {
                DBGF_TRACE("Callback card-tapped: ContinueOffline in polling thread returned %02X", x->pucData[0]);
            }
            else
            {
                DBGF_TRACE("Callback card-tapped error");
            }
        }
        else if (tag == TAG_BF10_CTLS_CBK_LEDS)
        {
            struct BTLVNode *x = NULL;
            if ((x = pxBTLVFindTag(node, pcBTLVTagStr(TAG_C8_LED_STATE))) != NULL)
            {
                if ((x->pucData[0] == 0) || (x->pucData[0] == 1) || (x->pucData[0] == 3) || (x->pucData[0] == 7) || (x->pucData[0] == 15))
                {
                    //ledState = x->pucData[0];
                    //BaseEvents* pEvents = BaseEvents::getInstance();
                    //pEvents->signalCtlsEvent(x->pucData[0]);
                    LOGF_TRACE("Callback CTLS_CBK_LEDS: TAG_LED_STATE = %02X", x->pucData[0]);
                }
            }
            else
            {
                LOGF_TRACE("Callback CTLS_CBK_LEDS error");
            }
        }
        else if(tag == TAG_BF14_CBK_TEXT_DISPLAY)
		{
			unsigned char callback_textID=0;

			iBTLVExtractTag(node,pcBTLVTagStr(TAG_DF8F12_DISPLAY_TEXT),&callback_textID, sizeof(callback_textID));
			if(callback_textID > 0)
			{
				if(thisObject->displayText_CB)
					thisObject->displayText_CB(callback_textID, thisObject->displayText_CB_obj);
			}
		}
        else
        {
            DBGF_TRACE("Unknown callback received: %s == 0x%02X", node->tcName, tag);
        }
    }
    vBTLVClear(&x_btlv);
}

#if 0

void EMVCtlsManager::setAppSelection_CB(EmvAppSelection_CB cb) {
	this->emvAppSelection_CB = cb;
}
#endif
/**
 *
 * @param trxAmount
 * @param curCode
 * @param curExponent
 * @return
 */
EMVCtlsManager::EMV_RESULT EMVCtlsManager::continueOffline() {
	EMV_ADK_INFO result;
	EMV_RESULT result2 = FAILURE;
   	EMV_CTLS_TRANSRES_TYPE res={0};
   	char temp[10];
   	std::string strTemp;
	
	EMV_CTLS_DATA_TYPE additionalTags;



   	result=EMV_ADK_NO_CARD;
    while(result==EMV_ADK_NO_CARD) {
		result = EMV_CTLS_ContinueOffline(&res);
		LOGF_TRACE("EMV_CTLS_ContinueOffline = %d", result);
		 usleep(100);
    }

	this->emvCtlsType = CTLS_UNDEF;
	if(res.StatusInfo & EMV_ADK_SI_CONTACTLESS_CHIP)
	{
		LOGF_TRACE("CTLS_CHIP");
		this->emvCtlsType = CTLS_CHIP;
	}
	else if(res.StatusInfo & EMV_ADK_SI_CONTACTLESS_MSR)
	{
		LOGF_TRACE("CTLS_MSR");
		this->emvCtlsType = CTLS_MSR;
	}

    if(this->emvCtlsType == CTLS_MSR){
    	this->passPay = true;

    	if(!this->parseTrack2(res.T_DF5D_CL_MAGSTRIPE_T2.tr2data, (size_t)(res.T_DF5D_CL_MAGSTRIPE_T2.tr2len))) return FAILURE;
    }else  if(this->emvCtlsType == CTLS_CHIP){
    	this->passPay = false;
		if(!this->parseTrack2(res.T_57_DataTrack2.tr2data, (size_t)(res.T_57_DataTrack2.tr2len))) return FAILURE;

	    this->tags[0x95] = "9505" + utils::convertHexToASCII(res.T_95_TVR, 5);

		this->tags[0x82] = "8202" + utils::convertHexToASCII(res.T_82_AIP, 2);
		this->tags[0x95] = "9505" + utils::convertHexToASCII(res.T_95_TVR, 5);

		sprintf(temp, "%02x", res.T_9F10_DataIssuer.issDataLen);
		strTemp = temp;
		this->tags[0x9F10] = "9F10" + strTemp + utils::convertHexToASCII(res.T_9F10_DataIssuer.issData, res.T_9F10_DataIssuer.issDataLen);

		sprintf(temp, "%02x", res.T_5F20_Cardholder.crdNameLen);
		strTemp = temp;
		this->tags[0x5F20] = "5F20" + strTemp + utils::convertHexToASCII(res.T_5F20_Cardholder.crdName, res.T_5F20_Cardholder.crdNameLen);


		this->tags[0x9F1A] = "9F1A02" + utils::convertHexToASCII(res.T_9F1A_TermCountryCode,2);
		this->tags[0x9F26] = "9F2608" + utils::convertHexToASCII(res.T_9F26_Cryptogramm,8);
		this->tags[0x9F27] = "9F2701" + utils::convertHexToASCII(&res.T_9F27_CryptInfo,1);
		this->tags[0x9F36] = "9F3602" + utils::convertHexToASCII(res.T_9F36_ATC,2);
		this->tags[0x9F37] = "9F3704" + utils::convertHexToASCII(res.T_9F37_RandomNumber,4);
		this->tags[0x9F02] = "9F0206" + utils::convertHexToASCII(res.T_9F02_TXNAmount,6);
		this->tags[0x9F03] = "9F0306" + utils::convertHexToASCII(res.T_9F03_TXNAdditionalAmount,6);
		this->tags[0x9F34] = "9F3403" + utils::convertHexToASCII(res.T_9F34_CVM_Res,3); // TODO RAUDI POR SI LAS MOSCAS QUITAR NO CONFIABLE FUENTE DE CONFIRMACION != GOOGLE MY BEST FRIEND

        LOGF_TRACE("---TSI...");
		//LOGF_TRACE("cardResponse.T_9B_TSI= %02x %02x", res.T_9B_TSI[0],
		//	res.T_9B_TSI[1]);
			
		LOGF_TRACE("res.T_9B_TSI= %02x %02x", res.T_9B_TSI[0],
			res.T_9B_TSI[1]);
			

		this->tags[0x9B] = "9B02" + utils::convertHexToASCII(res.T_9B_TSI,2);

		// jbf 20210327
		sprintf(temp, "%02x", res.T_84_DFName.aidlen);
		strTemp = temp;
		this->tags[0x84] = "84" + strTemp + utils::convertHexToASCII(res.T_84_DFName.AID, res.T_84_DFName.aidlen);
		LOGF_TRACE("Tag 84 DFName= %s", (this->tags[0x84]).c_str());
		
		//LOGF_TRACE("cardResponse.T_5F34_PANSequenceNo= %02x", res.T_5F34_PANSequenceNo[0]);
		LOGF_TRACE("res.T_5F34_PANSequenceNo= %02x, TRX_CTLS_5F34_PAN_SEQ_NUMBER= %02x", res.T_5F34_PANSequenceNo[0], TRX_CTLS_5F34_PAN_SEQ_NUMBER);		
		
		//if(res.T_5F34_PANSequenceNo[0] & TRX_CTLS_5F34_PAN_SEQ_NUMBER)  13Ene19 by JBF QUITANDO CONDICION PARA EL TAG 5F34
		//	this->tags[0x5F34] = "5F3401" + utils::convertHexToASCII(res.T_5F34_PANSequenceNo,1); 13Ene19 by JBF QUITANDO CONDICION PARA EL TAG 5F34

		memcpy(this->TVR, res.T_95_TVR, 5);

		LOGF_TRACE("TVR...");
		LOGAPI_HEXDUMP_RAW_TRACE(res.T_95_TVR, 5);
		/*
		this->tags[0x9F6E] = "9F6E04" + utils::convertHexToASCII(additionalTags.9F6E, 4);  //  Add Tag 9F6E by Patricia Gutierrez 13Dic19				
		//Form Factor
		LOGF_TRACE("additionalTags.9F6E %02x %02x %02x %02x", additionalTags.9F6E[0], additionalTags.9F6E[1], additionalTags.9F6E[2], additionalTags.9F6E[3]);
		*/
		LOGF_TRACE("---9F34...");
		LOGF_TRACE("res.T_9F34_CVM_Res= %02x %02x %02x", res.T_9F34_CVM_Res[0],
			res.T_9F34_CVM_Res[1], res.T_9F34_CVM_Res[2]);    // Added by Patricia Gutierrez 23Dic19		
			
		LOGF_TRACE("res.T_5F34_PANSequenceNo= %02x", res.T_5F34_PANSequenceNo[0]);		

    }


    switch(result) {
    	case EMV_ADK_TC:
			LOGF_TRACE("----------Transaction offline approved");
			this->requiresSignature = res.StatusInfo & EMV_ADK_SI_SIGNATURE_REQUIRED;
			result2 = APPROVED_OFFLINE;
			break;

		case EMV_ADK_ARQC:
			LOGF_TRACE("----------Transaction must go online");

			this->requiresOnlinePIN = res.StatusInfo & EMV_ADK_SI_ONLINE_PIN_REQUIRED;
			this->requiresSignature = res.StatusInfo & EMV_ADK_SI_SIGNATURE_REQUIRED;
			result2 = GO_ONLINE;
			break;

		case EMV_ADK_AAC:
			LOGF_TRACE("----------Transaction offline declined");
			result2 = DECLINED;
			break;

		case EMV_ADK_FALLBACK:
			LOGF_TRACE("----------Transaction must go fallback");
			result2 = FALLBACK;
			break;

		default:
			if(displayText_CB){
				LOGF_TRACE("----------Transaction must go default");
				displayText_CB(result, displayText_CB_obj);
				resultCtls = result;
			}
			break;
    }

	this->stopTransaction();
	LOGF_TRACE("-------Result 2 -------");
	return result2;
}


bool EMVCtlsManager::getPassPay(){
	return this->passPay;
}

std::string EMVCtlsManager::getPAN() {
	return this->PAN;
}



std::string EMVCtlsManager::getExpDate() {
	return this->expDate;
}

std::string EMVCtlsManager::getTrack2() {
	return this->track2;
}

bool EMVCtlsManager::parseTrack2(unsigned char *buffer, size_t len) {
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


std::string EMVCtlsManager::getTag(unsigned long tagID, bool onlyValue) {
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
		result = EMV_CTLS_fetchTxnTags(EMV_ADK_FETCHTAGS_NO_EMPTY, &tagID, 1, buffer, sizeof(buffer), &len);
		if(result!=EMV_ADK_OK) {
			LOGF_TRACE("EMV_CTLS_fetchTxnTags = %d", result);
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


EMVCtlsManager::EMV_RESULT EMVCtlsManager::setupInitialConfig (	unsigned char trxType, std::string trxDate, std::string trxTime,
															  	  std::string trxSeqNbr, std::string trxAmount, std::string trxCashback,
															  	  std::string curCode, unsigned char curExponent) {

	memset(&this->emvStartData, 0, sizeof(this->emvStartData));
	memset(this->emvStartData.Info_Included_Data, 0, 8);

	this->emvStartData.TransType = trxType;
	this->emvStartData.Info_Included_Data[0] |=  INPUT_CTLS_SEL_TTYPE;

	while(trxSeqNbr.size()<8) trxSeqNbr.insert((size_t)0, 8-trxSeqNbr.size(), '0');
   	utils::convertASCII2BCD(trxSeqNbr, emvStartData.TXN_Data.TransCount);
	LOGF_TRACE("TXN_Data.TransCount...");
    LOGAPI_HEXDUMP_RAW_TRACE(emvStartData.TXN_Data.TransCount, 4);
	this->emvStartData.Info_Included_Data[1] |=  INPUT_CTLS_SEL_TXN_COUNTER;


    utils::convertASCII2BCD(trxDate, emvStartData.TXN_Data.Date);
   	utils::convertASCII2BCD(trxTime, emvStartData.TXN_Data.Time);
	this->emvStartData.Info_Included_Data[0] |=  INPUT_CTLS_SEL_TIME | INPUT_CTLS_SEL_DATE;


	while(trxAmount.size()<12) trxAmount.insert((size_t)0, 12-trxAmount.size(), '0');
	utils::convertASCII2BCD(trxAmount, this->emvStartData.TXN_Data.Amount);
	this->emvStartData.Info_Included_Data[0] |=  INPUT_CTLS_SEL_AMOUNT;

	while(curCode.size()<4) curCode.insert((size_t)0, 4-curCode.size(), '0');
	utils::convertASCII2BCD(curCode, this->emvStartData.TXN_Data.CurrencyTrans);
	this->emvStartData.Info_Included_Data[0] |=  INPUT_CTLS_SEL_AMOUNT_CURRENCY;

	this->emvStartData.TXN_Data.ExpTrans = curExponent;
	this->emvStartData.Info_Included_Data[0] |=  INPUT_CTLS_SEL_CUREXPONENT;

	while(trxCashback.size()<12) trxCashback.insert((size_t)0, 12-trxCashback.size(), '0');
	utils::convertASCII2BCD(trxCashback, this->emvStartData.TXN_Data.Cashback_Amount);
	this->emvStartData.Info_Included_Data[1] |=  INPUT_CTLS_SEL_CB_AMOUNT;


	LOGF_TRACE("AMOUNT : ");
	LOGAPI_HEXDUMP_RAW_TRACE(this->emvStartData.TXN_Data.Amount, 6);


	LOGF_TRACE("CASHBACK : ");
	LOGAPI_HEXDUMP_RAW_TRACE(this->emvStartData.TXN_Data.Cashback_Amount, 6);


	LOGF_TRACE("TRANSTYPE : ");
	LOGAPI_HEXDUMP_RAW_TRACE(&this->emvStartData.TransType, 1);



	this->emvStartData.TXN_Data.Online_Switch = 0;
	this->emvStartData.Info_Included_Data[1] |=  INPUT_CTLS_SEL_ONLINE_SWITCH;

	//this->emvStartData.TxnOptions[0] |= CLTRXOP_PP_TORNTXN_RESET;
	//this->emvStartData.TxnOptions[1] |= CLTRXOP_NO_BUL12;
	//this->emvStartData.TxnOptions[1] |= CLTRXOP_SPURIOUS_CARD_DETECT;
	this->emvStartData.Info_Included_Data[1] |=  INPUT_CTLS_SEL_TXN_OPTIONS;




	this->emvStartData.ServerPollTimeout = 0;
	this->emvStartData.Info_Included_Data[1] |= INPUT_CTLS_SEL_POLL_TIMEOUT;

	this->emvStartData.passthroughCardTypes = CLTRX_PASSTHROUGH_OFF;
	this->emvStartData.Info_Included_Data[1] |= INPUT_CTLS_SEL_PASSTHROUGH;


	EMV_CTLS_STARTRES_TYPE xSelectResCTLS;
	memset(&xSelectResCTLS, 0, sizeof(EMV_CTLS_STARTRES_TYPE));
	int res = EMV_CTLS_SetupTransaction (&this->emvStartData, &xSelectResCTLS);
	LOGF_TRACE ("EMV_CTLS_SetupTransaction = %d", res);

	if(res!=EMV_ADK_OK) return FAILURE;

	return SUCCESS;


}

EMVCtlsManager::EMV_RESULT EMVCtlsManager::stopTransaction() {
	EMV_CTLS_SmartPowerOff(0);
	//EMV_CTLS_LED(0, CONTACTLESS_LED_MODE_OFF);
	vfigui::uiLayout(this->curLayout.c_str());
	return SUCCESS;
}


bool EMVCtlsManager::isOnlinePINRequired() {
	return this->requiresOnlinePIN;
}

bool EMVCtlsManager::isSignatureRequired() {
	return this->requiresSignature;
}

EMVCtlsManager::EMV_RESULT  EMVCtlsManager::continueOnline(std::string hostRespCode) {
	EMV_CTLS_HOST_TYPE hostResponseData;
	EMV_CTLS_TRANSRES_TYPE transResult;
	int result;

	memset(&hostResponseData, 0, sizeof(hostResponseData));
	memset(&transResult, 0, sizeof(transResult));

	hostResponseData.OnlineResult = true;
	hostResponseData.Info_Included_Data[0] |= INPUT_CTLS_ONL_ONLINE_RESP;
	memcpy(hostResponseData.AuthResp,hostRespCode.c_str(), 2);
	hostResponseData.Info_Included_Data[0] |= INPUT_CTLS_ONL_AUTH_RESP;
	result = EMV_CTLS_ContinueOnline(&hostResponseData, &transResult);
	switch (result){
		case EMV_ADK_TC:
			return SUCCESS;
		default:
			return FAILURE;
	}

}

/*
EMVCtlsManager::EMV_RESULT  EMVCtlsManager::setAppConfigDEPRECATED(EMV_CTLS_APPLI_TYPE* pxAID, EMV_CTLS_APPLIDATA_TYPE* pxAppliData){
    EMV_RESULT result = FAILURE;
    LOGF_TRACE("updateConfig");
    int res;

    res = EMV_CTLS_SetAppliData(EMV_ADK_SET_ONE_RECORD, pxAID, pxAppliData);
    LOGF_TRACE("SET APP DATA RESULT: %d",res);

    if( res == EMV_ADK_OK)
    {
    	result = SUCCESS;
    }
    return result;
}
*/

EMVCtlsManager::EMV_RESULT  EMVCtlsManager::setAppConfig(EMV_CTLS_APPLI_TYPE* pxAID, EMV_CTLS_APPLIDATA_SCHEME_SPECIFIC_TYPE* pxAppliData){
    EMV_RESULT result = FAILURE;
    return result;
}

void EMVCtlsManager::addCTLSApp(EMV_CTLS_APPLI_KERNEL_TYPE* aid) {
	this->registeredApps.push_back(aid);
}

EMVCtlsManager::EMV_CTLS_TYPE EMVCtlsManager::getCtlsType ()
{
	LOGF_TRACE ("getCtlsType");
	LOGF_TRACE ("ctlstype=%d",this->emvCtlsType);
	return this->emvCtlsType;
}

int EMVCtlsManager::getCtlsResult(){
	LOGF_TRACE ("getCtlsResult");
	LOGF_TRACE ("CTLS ERROR =%d",this->resultCtls);
	return this->resultCtls;
}
