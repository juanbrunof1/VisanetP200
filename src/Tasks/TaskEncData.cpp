// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskEncData.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

//jbf tempo #include <svcsec.h>
#include <svcsec.h>
//#include <svcsec_api.h>
#include <log/liblog.h>
#include <sec/libseccmd.h>

#include "../Enc/cutil.h"
#include "../Enc/TripleDes.h"

#include "../Utils/Converter.h"

TaskEncData::~TaskEncData() {}

TaskEncData::TASK_RESULT TaskEncData::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result=FAILURE;
	int res;
	uint8_t errCode=0;
	unsigned char *packedMsg;
	size_t msgSize;
	core::Table *table;
	std::stringstream sqlQuery;
	unsigned int recID_Completion;
	std::string cardPAN;
	std::string track2;
	std::string magCard;
	std::string encTrack2;
	std::string encPAN;
	std::string encCardName;
	std::string encF55;
	std::string encMagCard;
	std::string F55;
	std::string pad;
	std::string panSize =  Converter::AsciiToHex(Converter::DecimalToHex( (std::string(td->card_pan).size() + 1)/ 2) );
	std::string track2Size =  Converter::AsciiToHex(Converter::DecimalToHex( (std::string(td->card_track2).size() + 1)/ 2) );

	encPAN = "";
	encTrack2 = "";
	encMagCard = "";
	pad = "";
	int f55DataLength; // Patricia Gutierrez 03Dic19

	// Encrypt sensitive data ------------------------------------------------------------------------------

	context->getSecManager()->selectHost(1);
	context->getSecManager()->selectKey(1);

	////
	////	 keyDataStr = "A0120K0T443030303030303030303030303030303030304E3030333288888888888888888888888888888888FFFFFFFFFFFFFFFF0000000000000000";
	////	      ret = com_verifone_seccmd::Sec_UpdateKey(1, KEY_TYPE_TPK_FOR_KEK, (char *)keyDataStr.c_str(), keyDataStr.size(), &errCode, 50000);
	////	      LOGF_TRACE("\tSec_UpdateKey() >>>>>>>>>>>>>>>>>> returns %x, err code=%d", ret, errCode);
	////	      LOGF_INFO("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< test Update Master Key <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<");
# if 0 //QUITAR HARD CODE
	unsigned char buffer1[500];
	size_t len1;
	core::utils::convertASCII2Hex("BB1C6BD9904A124AC3CAFE785B5C46F9", buffer1, &len1);
	LOGF_TRACE("--Sec_UpdateKey-- ENCKEY = [%s]", "BB1C6BD9904A124AC3CAFE785B5C46F9");
	LOGAPI_HEXDUMP_RAW_TRACE((char*)buffer1, 16);
#endif
	LOGF_TRACE("--Sec_UpdateKey-- UpK_HostId[%d]", 1);
	LOGF_TRACE("--Sec_UpdateKey-- UpK_KeyType[%X]", KEY_TYPE_TPK_FOR_ENC_DATA);
	LOGF_TRACE("--Sec_UpdateKey-- aKeyData[%s]", (char*)td->getTextVar("CMD_PrompMessage7").c_str());
	LOGF_TRACE("--Sec_UpdateKey-- uiKeyDataLen[%d]", 16);
	LOGF_TRACE("--Sec_UpdateKey-- timeout[%d]", 5000);
	LOGF_TRACE("--Sec_UpdateKey-- aKeyData:");
	res = com_verifone_seccmd::Sec_UpdateKey(1, KEY_TYPE_TPK_FOR_ENC_DATA, (char*)td->getTextVar("CMD_PrompMessage7").c_str(), 16, &errCode, 5000);
//	res = com_verifone_seccmd::Sec_UpdateKey(1, KEY_TYPE_TPK_FOR_ENC_DATA, (char*)buffer1, 16, &errCode, 5000);
	LOGF_TRACE("--Sec_UpdateKey-- res[%d]", res);
//	std::string data = "0B4000000000000739B1212FFFFFFFFF";
//	std::string encrypted;
//	encryptDataVN(data, encrypted);
//	LOGF_TRACE("DATA>>>>>>>>>>>>>>>>>> %s", encrypted.c_str());

	//encryptDataVN(data, encrypted);

	//LOGF_TRACE("DATA>>>>>>>>>>>>>>>>>> %s", encrypted.c_str());

	LOGF_TRACE("ENTRY MODE>>>>>>>>>>>>>>>>>> %d", td->entryMode);
	//LOGF_TRACE("track2Size = %s",  track2Size.c_str());
	//LOGF_TRACE("card_track2 = %s",  td->card_track2);

	if (td->entryMode==td->ENTRY_MODE_MSR){
		//TODO: En la documentacion que envio VIsanet No queda Claro este 11
		cardPAN = "11" + std::string(td->card_track2);
		unsigned int i = cardPAN.find('D');
		cardPAN = cardPAN.substr(0, i + 13) + "B";
		LOGF_TRACE("card_pan = %s", cardPAN.c_str());
		if(encryptDataVN(cardPAN, encPAN)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("core_encryption_failed"));
			LOGF_TRACE("EMV PAN = %s", td->card_pan);
			return FAILURE;
		}

		LOGF_TRACE("track2 original = %s", td->card_track2);
		track2 = track2Size + std::string(td->card_track2);
		LOGF_TRACE("track2 size 	=  %s", track2Size.c_str());
		pad =  std::string(48 - track2.size(), 'F');
		LOGF_TRACE("track2 pad 		=  %s", pad.c_str());
		track2 += pad;
		LOGF_TRACE("track2 = %s", track2.c_str());
		if(strlen(td->card_track2) && encryptDataVN(track2, encTrack2)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("core_encryption_failed"));
			LOGF_TRACE("EMV TRACK = %s", td->card_track2);
			return FAILURE;
		}

		magCard = cardPAN + "^" + td->getTextVar("card_name").c_str() + "^" + "120310135049321";
		LOGF_TRACE("track2 = %s", track2.c_str());
				if(strlen(td->card_track2) && encryptDataVN(magCard, encMagCard)!=core::SecurityManager::SUCCESS) {
					core::Error::setDescription(context->getDictionary()->getToken("core_encryption_failed"));
					LOGF_TRACE("EMV TRACK = %s", td->card_track2);
					return FAILURE;
				}
	}

	if (td->entryMode==td->ENTRY_MODE_MANUAL){
		cardPAN = "0B" + std::string(td->card_pan) + "B" +  std::string(td->card_exp_date) + "FFFFFFFFF";

		LOGF_TRACE("track2 = %s", cardPAN.c_str());
		if(encryptDataVN(cardPAN, encPAN)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("core_encryption_failed"));
			LOGF_TRACE("EMV PAN = %s", td->card_pan);
			return FAILURE;
		}
	}

	if (td->entryMode==td->ENTRY_MODE_CHIP || td->entryMode==td->ENTRY_MODE_CTLS){

        // Patricia Gutierrez 03Dic19
        f55DataLength = (int) td->getTextVar("F55").size();
		
		LOGF_TRACE("----------f55DataLength = %d", f55DataLength);
		//LOGF_TRACE("F55 = %s", F55.c_str());			
		
		if (f55DataLength/2 > 255) {
			
			LOGF_TRACE("----------f55DataLength = %d", f55DataLength/2);            
        }
		// Patricia Gutierrez 03Dic19
		
		if((td->getTextVar("F55").size()/2) > 255)
			F55 = Converter::AsciiToHex(Converter::DecimalToHex((int)td->getTextVar("F55").size()/2)) + td->getTextVar("F55");
		else
			F55 = "00" + Converter::AsciiToHex( Converter::DecimalToHex((int)td->getTextVar("F55").size()/2)) + td->getTextVar("F55");

        LOGF_TRACE("F55 = %s", F55.c_str()); // Patricia Gutierrez 03Dic19

		if (encryptDataVN(F55.c_str(),encF55)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("core_encryption_failed"));
			LOGF_TRACE("MALLLL");
			return FAILURE;
		}

		cardPAN = panSize + std::string(td->card_pan);

		// pgc 20210531
		// panSize += 5 // Considering 1 byte (delimitador 'D') + 4 byte Expiration Date 
		cardPAN = cardPAN + "D"; 
		cardPAN = cardPAN + std::string(td->card_exp_date); 
		// pgc 20210531

		pad =  std::string(32 - cardPAN.size(), 'F');
		cardPAN += pad;
#if 0 //QUITAR HARD CODE
		cardPAN = std::string("084761739001010010FFFFFFFFFFFFFF");
#endif
		LOGF_TRACE("cardPAN = %s", cardPAN.c_str());

		if(encryptDataVN(cardPAN, encPAN)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("core_encryption_failed"));
			LOGF_TRACE("EMV PAN = %s", td->card_pan);
			return FAILURE;
		}


		//TRACK2
		unsigned char temp[49];
		memset(temp,70, 49);
		temp[48]=0;


		// remove track 2 sentinel and separators
		std::string tracktemp = td->card_track2;
		int i = tracktemp.find(';');
		if(i!=std::string::npos) tracktemp.replace(i, 1, "");
		i = tracktemp.find('?');
		if(i!=std::string::npos) tracktemp.replace(i, tracktemp.size()-i, "");
		i = tracktemp.find('=');
		if(i!=std::string::npos) tracktemp.replace(i, 1, "D");

		//LOGF_TRACE("tracktemp = %s",  tracktemp.c_str());
		strcpy(td->card_track2, tracktemp.c_str());

		// TODO: Raudi
		// VX 134427808001112223337D22122011822239289FFFFFFFFF
		// MX 374427808001112223337D22122011822239289FFFFFFFFF
		// SC 37 Mal es 13 Que es El Largo del Pan en Hex
		int trackLen = std::string(td->card_track2).size();
		if ((trackLen == 38) && (td->entryMode==td->ENTRY_MODE_CTLS)) {
			trackLen = 37;
			td->card_track2[trackLen] = 'F';
			LOGF_TRACE("track2 original = %s", td->card_track2);
		}
		memcpy(temp, Converter::NumberToString(trackLen).c_str(), 2);

		memcpy(temp + 2, td->card_track2, trackLen);
		//LOGF_TRACE("trackLen = %d",  trackLen);
		//LOGF_TRACE("card_track2 = %s",  td->card_track2);

		//pppppppppppppppp x YYMM sss ddddddddddddd�(p=PAN,x=separator, YYMM=expiry date, s=service code,d=discretionary data)
		if(strlen(td->card_track2) && encryptDataVN(std::string((char*)temp), encTrack2)!=core::SecurityManager::SUCCESS) {
			core::Error::setDescription(context->getDictionary()->getToken("core_encryption_failed"));
			LOGF_TRACE("EMV TRACK = %s", td->card_track2);
			return FAILURE;
		}
	}

	LOGF_TRACE("encPAN = %s", encPAN.c_str());
	LOGF_TRACE("encTrack2 = %s",  encTrack2.c_str());
	LOGF_TRACE("encMagCard = %s",  encMagCard.c_str());
	LOGF_TRACE("F55 Enc = %s",  encF55.c_str());

	td->setTextVar("cardPAN", Converter::HexToAscii(encPAN.c_str()));
	td->setTextVar("cardtrack2", Converter::HexToAscii(encTrack2.c_str()));
	td->setTextVar("encMagCard", Converter::HexToAscii(encMagCard.c_str()));

	if (td->entryMode==td->ENTRY_MODE_CHIP || td->entryMode==td->ENTRY_MODE_CTLS)
		td->setTextVar("F55", Converter::HexToAscii(encF55.c_str()));


	return SUCCESS;

}
