// related header --------------------------------------------------------------------------------------
#include "SecurityManager.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdint.h>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
#include <sec/libseccmd.h>
#ifndef _VRXEVO	
//jbf tempo #include <svcsec.h>
#include <svcsec.h>
//#include <svcsec_api.h>
#else
#include <svc_sec.h>	
#endif
// project headers -------------------------------------------------------------------------------------
#include "../utils/utils.h"
#include <unistd.h>  //pgc 22May21

using namespace core;

#define SUBDEV			0								// Script Index as declared in VSS file

SecurityManager::SecurityManager() {
	this->currentHostId = 0;
}

SecurityManager::SECURITY_RESULT SecurityManager::initialize() {
	int result=FAILURE; 
	std::string version;
	uint8_t errCode=0;
	LOGF_TRACE("--SecurityManager-- initialize ");
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_Init();
	LOGF_TRACE("--SecurityManager-- initialize - Sec_Init[%d]", result);
	if(result!=0)
	{
		LOGF_TRACE("--SecurityManager-- initialize - return[%d]", FAILURE);
		return FAILURE;
	}

	result = com_verifone_seccmd::Sec_GetVersions(&version, &errCode, 30000);
	LOGF_TRACE("--SecurityManager-- initialize - Sec_GetVersions[%d][%s][%X]", result, version.c_str(), errCode);
	/*result = Sec_Init();
	if(result!=0) {
		LOGF_TRACE("Sec_Init = %d  %s", result);
		return FAILURE;
	}

	result = Sec_GetVersions(&version, &errCode, 2000);
	LOGF_TRACE("Sec_GetVersions = %d  %s", result, version.c_str());*/
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	LOGF_TRACE("--SecurityManager-- initialize - return[%d]", SUCCESS);
	return SUCCESS;
}

SecurityManager::SECURITY_RESULT SecurityManager::resetKeys() {
	int result;

	result = iPS_DeleteKeys(DEL_ALL);
	if(result!=0) return FAILURE;

	result = iPS_LoadSysClearKey((unsigned char ) 0x00, (unsigned char *) "\x12\x34\x56\x78\x90\x12\x34\x56\xAB\xCD\xEF\xAB\xCD\xEF\xAB\xCD");
	//result = iPS_LoadSysClearKey((unsigned char ) 0x00, (unsigned char *) "\xD7\x0F\xDF\x8A\xE9\x92\xE9\x65\xD7\x0F\xDF\x8A\xE9\x92\xE9\x65");
	LOGF_TRACE("--SecurityManager-- resetKeys result[%d] iPS_LoadSysClearKey", result);
	LOGAPI_HEXDUMP_RAW_TRACE((char*)"\x12\x34\x56\x78\x90\x12\x34\x56\xAB\xCD\xEF\xAB\xCD\xEF\xAB\xCD", 16);
	if(result!=0) return FAILURE;
	LOGF_TRACE("--SecurityManager-- resetKeys return[%d]", SUCCESS);
	return SUCCESS;

}

SecurityManager::SECURITY_RESULT SecurityManager::selectHost(unsigned char hostID) {
	int result;
	uint8_t errCode=0;
	LOGF_TRACE("--selectHost-- hostID[%d]", hostID);
    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_SelectHostConf(hostID, &errCode);
	//result = Sec_SelectHostConf(hostID, &errCode);
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	LOGF_TRACE("--selectHost-- Sec_SelectHostConf[%d] hostID[%d] errCode[%X]", result, hostID, errCode);
	if(result!=0)
	{
		LOGF_TRACE("--selectHost--  result= %d  errCode = %d", result, errCode);
		return FAILURE;
	}
	this->currentHostId = hostID;
	LOGF_TRACE("--selectHost-- return[%d] currentHostId[%d]", SUCCESS, this->currentHostId);
	return SUCCESS;
}


SecurityManager::SECURITY_RESULT SecurityManager::loadMasterKey(unsigned char scriptIdx, unsigned char keyIdx, unsigned char* masterKey, size_t keyLen) {
	int result;
	char buffer[8+1];
	LOGF_TRACE("--loadMasterKey-- currentHostId[%d]", this->currentHostId);
	if(this->currentHostId==0) return FAILURE;  // PGC Migraci�n ADK 4.7.5
	if(keyLen%8)
	{
		LOGF_TRACE("--loadMasterKey-- [%d] return[%d]", keyLen%8, FAILURE);
		return FAILURE;
	}
	memset(buffer, 0, sizeof(buffer));
	result = iPS_GetScriptStatus(scriptIdx, (unsigned char*)buffer);
	LOGF_TRACE("--loadMasterKey-- result[%d]iPS_GetScriptStatus", result);
	if(result!=0)
	{
		LOGF_TRACE("--loadMasterKey-- iPS_GetScriptStatus[%d][%s]", result, buffer);
#ifdef _VRXEVO
		result = iPS_InstallScript("MSK10122.vso");
#else
		result = iPS_InstallScript();
#endif
		LOGF_TRACE("--loadMasterKey-- iPS_InstallScript = [%d]", result);
	}

	for(int i=0; i<keyLen/8; i++) {
		result = iPS_LoadMasterClearKey(scriptIdx, i, &masterKey[i*8]);
		LOGF_TRACE("--loadMasterKey-- result[%d]iPS_LoadMasterClearKey - scriptIdx[%X] idx[%d] KeyData:", result, scriptIdx, i);
		LOGAPI_HEXDUMP_RAW_TRACE((char*)&masterKey[i*8], 8);
		if(result!=0) {
			LOGF_TRACE("--loadMasterKey-- iPS_LoadMasterClearKey[%d] return[%d]", result, FAILURE);
			return FAILURE;
		}
	}
	LOGF_TRACE("--loadMasterKey-- return[%d]", SUCCESS);
	return SUCCESS;
}

SecurityManager::SECURITY_RESULT SecurityManager::selectKey(unsigned char keyID) {
	int result;
	LOGF_TRACE("--selectKey-- currentHostId[%d] keyID[%X]", this->currentHostId, keyID);
	if(this->currentHostId==0) return FAILURE;

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_SetKSId(this->currentHostId, keyID);
	//result = Sec_SetKSId(this->currentHostId, keyID);
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	LOGF_TRACE("--selectKey-- result[%d] Sec_SetKSId", result);
	if(result!=0) {
		LOGF_TRACE("--selectKey-- return[%d]", FAILURE);
		return FAILURE;
	}
	LOGF_TRACE("--selectKey-- return[%d]", SUCCESS);
	return SUCCESS;
}



SecurityManager::SECURITY_RESULT SecurityManager::updateMACEncKey(char *key) {
	int result;
	uint8_t errCode=0;
	unsigned char buffer[16*3];
	size_t len;
	LOGF_TRACE("--updateMACEncKey-- currentHostId[%d] [%s]", this->currentHostId,key);
	if(this->currentHostId==0) return FAILURE;

	utils::convertASCII2Hex(key, buffer, &len);

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_UpdateKey(this->currentHostId, KEY_TYPE_TAK_FOR_GEN_MAC, (char*)buffer, len, &errCode, 3000);
    //result = Sec_UpdateKey(this->currentHostId, KEY_TYPE_TAK_FOR_GEN_MAC, (char*)buffer, len, &errCode, 3000);	
    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5	
	LOGF_TRACE("--updateMACEncKey-- Sec_UpdateKey[%d]  errCode[%X]", result, errCode);
	if(result!=0) {
		LOGF_TRACE("--updateMACEncKey-- return[%d]", FAILURE);
		return FAILURE;
	}
	LOGF_TRACE("--updateMACEncKey-- return[%d]", SUCCESS);
	return SUCCESS;

}


SecurityManager::SECURITY_RESULT SecurityManager::updatePINEncKey(char *key) {
	int result;
	uint8_t errCode=0;
	unsigned char buffer[16*3];
	size_t len;
	LOGF_TRACE("--updatePINEncKey-- currentHostId[%d] [%s]", this->currentHostId,key);
	if(this->currentHostId==0) return FAILURE;

	utils::convertASCII2Hex(key, buffer, &len);

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_UpdateKey(this->currentHostId, KEY_TYPE_TPK_FOR_PIN, (char*)buffer, len, &errCode, 3000);
	//result = Sec_UpdateKey(this->currentHostId, KEY_TYPE_TPK_FOR_PIN, (char*)buffer, len, &errCode, 3000);
    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5	
	LOGF_TRACE("--updatePINEncKey-- Sec_UpdateKey[%d]  errCode[%X]", result, errCode);
	if(result!=0) {
		LOGF_TRACE("--updatePINEncKey-- return[%d]", FAILURE);
		return FAILURE;
	}
	LOGF_TRACE("--updatePINEncKey-- return[%d]", SUCCESS);
	return SUCCESS;
}

SecurityManager::SECURITY_RESULT SecurityManager::updateDataEncKey(char *key) {
	int result;
	uint8_t errCode=0;
	unsigned char buffer[16*3];
	size_t len;
	LOGF_TRACE("--updateDataEncKey-- currentHostId[%d] [%s]", this->currentHostId,key);
	if(this->currentHostId==0) return FAILURE;

	utils::convertASCII2Hex(key, buffer, &len);

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_UpdateKey(this->currentHostId, KEY_TYPE_TPK_FOR_ENC_DATA, (char*)buffer, len, &errCode, 3000);
    //result = Sec_UpdateKey(this->currentHostId, KEY_TYPE_TPK_FOR_ENC_DATA, (char*)buffer, len, &errCode, 3000);	
    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5	
	LOGF_TRACE("--updateDataEncKey-- Sec_UpdateKey[%d]  errCode[%X]", result, errCode);
	if(result!=0) {
		LOGF_TRACE("--updateDataEncKey-- return[%d]", FAILURE);
		return FAILURE;
	}

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_UpdateKey(this->currentHostId, KEY_TYPE_TPK_FOR_DEC_DATA, (char*)buffer, len, &errCode, 3000);
    //result = Sec_UpdateKey(this->currentHostId, KEY_TYPE_TPK_FOR_DEC_DATA, (char*)buffer, len, &errCode, 3000);	
    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5	
	LOGF_TRACE("--updateDataEncKey-- Sec_UpdateKey[%d]  errCode[%X]", result, errCode);
	if(result!=0) {
		LOGF_TRACE("--updateDataEncKey-- return[%d]", FAILURE);
		return FAILURE;
	}
	LOGF_TRACE("--updateDataEncKey-- return[%d]", SUCCESS);
	return SUCCESS;
}

SecurityManager::SECURITY_RESULT SecurityManager::calculateMAC(unsigned char* input, size_t len, unsigned char* output) {
	int result;
	uint8_t errCode=0;

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	com_verifone_seccmd::MACData data;
	com_verifone_seccmd::genMAC MAC;
	//MACData data;
	//genMAC MAC;
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	LOGF_TRACE("--calculateMAC-- currentHostId[%d]", this->currentHostId);
	if(this->currentHostId==0) return FAILURE;

	memset(&data, 0, sizeof(data));

	data.pData = input;
	data.uiLen = len;

	MAC.pMAC =  output;
	MAC.ucMACLen = 8;

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_GenerateMAC(this->currentHostId, 0, 1, &data, &MAC, &errCode, 5000);
	//result = Sec_GenerateMAC(this->currentHostId, 0, 1, &data, &MAC, &errCode, 5000);
    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5	
	LOGF_TRACE("--calculateMAC-- Sec_GenerateMAC[%d]  errCode[%X]", result, errCode);
	if(result!=0) {
		LOGF_TRACE("--calculateMAC-- result = %d   errCode = %d", result, errCode);
		return FAILURE;
	}
	LOGF_TRACE("--calculateMAC-- return[%d]", SUCCESS);
	return SUCCESS;
}

SecurityManager::SECURITY_RESULT SecurityManager::checkMasterKey(unsigned char scriptIdx, unsigned char keyIdx) {	

	int result;
	LOGF_TRACE("--checkMasterKey-- currentHostId[%d] keyIdx[%d]", this->currentHostId, keyIdx);
	if(this->currentHostId==0) return FAILURE;

	result = iPS_CheckMasterKey(this->currentHostId, keyIdx, NULL);
	LOGF_TRACE("--checkMasterKey-- Sec_UpdateKey[%d] ", result);
	if(result!=0) return FAILURE;

	LOGF_TRACE("--checkMasterKey-- return[%d]", SUCCESS);
	return SUCCESS;

/*	int result;
	uint8_t errCode=0;

	if(this->currentHostId==0) return FAILURE;


	result = Sec_SelectHostConf(this->currentHostId, &errCode);
	LOGF_TRACE("Sec_SelectHostConf = %d  err = %d", result, errCode);
	if(result!=0) {
		return FAILURE;
	}
	else if(errCode==RESP_CODE_MISSING_TMK_OR_DUKPT_KEY) {
		LOGF_TRACE("Missing MK/DUKPT key");
		return FAILURE;
	}

	return SUCCESS;*/

}

SecurityManager::SECURITY_RESULT SecurityManager::checkMACKey(unsigned char scriptIdx, unsigned char keyIdx) {
	int result;
	unsigned char buffer[1];
	unsigned char outBuffer[50];
	unsigned short outBufferSize=0;
	if(this->currentHostId==0) return FAILURE;

	buffer[0]=KEY_TYPE_TAK_FOR_GEN_MAC;
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = iPS_ExecuteScript(scriptIdx, 0x38, 1, buffer, sizeof(outBuffer), &outBufferSize, outBuffer);
	//result = iPS_ExecuteScript(this->currentHostId, 0x38, 1, buffer, sizeof(outBuffer), &outBufferSize, outBuffer);
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	LOGF_TRACE("--checkMACKey-- result[%d]", result);
	if(result==0) return SUCCESS;
	LOGF_TRACE("--checkMACKey-- return[%d]", FAILURE);
	return FAILURE;
}


SecurityManager::SECURITY_RESULT SecurityManager::enterAndEncryptPIN (	std::string htmlFile,
																		std::string textLine1,
																		std::string textLine2,
																		//std::string formattedAmount,
																		std::string PAN,
																		PIN_ENTRY_TYPE entryType,
																		unsigned char minLen,
																		unsigned char maxLen,
																		std::string &encryptedPinBlock) {

	int result;
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	com_verifone_seccmd::PINParams_v2 stPINParams;
	com_verifone_seccmd::PINBlockParams stPINBlockParams;
	com_verifone_seccmd::PropData propData;
	com_verifone_seccmd::EncPINBlock stPINBlock;

	//PINParams_v2 stPINParams;
	//PINBlockParams stPINBlockParams;
	//PropData propData;
	//EncPINBlock stPINBlock;	
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	uint8_t errCode=0;
	uint8_t encryptedPB[8];
	LOGF_TRACE("--enterAndEncryptPIN-- currentHostId[%d]", this->currentHostId);
	LOGF_TRACE("***********HOST ID: %u", this->currentHostId);
	if(this->currentHostId==0) return FAILURE;

	memset(&stPINParams, 0, sizeof(stPINParams));
	memset(&stPINBlockParams, 0, sizeof(stPINBlockParams));
	memset(&propData, 0, sizeof(propData));
	memset(&stPINBlock, 0, sizeof(stPINBlock));
	memset(encryptedPB, 0, sizeof(encryptedPB));

	stPINParams.pPinTextHtmlPath = (unsigned char *)htmlFile.c_str();
	stPINParams.PinEntryType = (u_char)entryType;
	stPINParams.PinTryFlag = 0;
	stPINParams.PINMessageText = (u_char*)textLine1.c_str();
	stPINParams.AmountText = (u_char*)textLine2.c_str();
	stPINParams.AddScreenText = (u_char*)textLine1.c_str();
	stPINParams.AddScreenText2 = (u_char*)textLine2.c_str();
	stPINParams.MinPINLength = minLen;
	stPINParams.MaxPINLength = maxLen;
	stPINParams.PinCancel = 0;
	//stPINParams.TransAmount.pTAData = new uint8_t[6];

	stPINBlockParams.pPAN = (u_char *)PAN.c_str();
	stPINBlockParams.PinBlockFormat = 0;

	stPINBlock.pPINBlock = encryptedPB;
	stPINBlock.ucPINBlockLen = 8;

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_EnterAndHoldPIN (	this->currentHostId,
    //result = Sec_EnterAndHoldPIN (	this->currentHostId,
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
														&stPINParams,
														0,
														&errCode);

	LOGF_TRACE("--enterAndEncryptPIN-- Sec_EnterAndHoldPIN[%d]   errCode=[%d]", result, errCode);
	if(result!=0) {
		return FAILURE;
	}
	else {
		switch(errCode) {
			case RESP_CODE_PIN_BYPASS:
				return PINBYPASS;
			case RESP_CODE_PIN_CANCEL:
				return CANCEL;
			case RESP_CODE_TIMEOUT:
				return TIMEOUT;
			case RESP_CODE_SUCCESS:
				break;
			default:
				return FAILURE;
		}
	}

//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_RetrieveEncryptedPIN(	this->currentHostId,
    //result = Sec_RetrieveEncryptedPIN(	this->currentHostId,	
//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5	
															&stPINBlockParams,
															0,
															propData,
															&stPINBlock,
															&errCode);

	if(result!=0 || errCode!=0) {
		LOGF_TRACE("--enterAndEncryptPIN-- Sec_RetrieveEncryptedPIN[%d]   errCode[%d]", result, errCode);
		return FAILURE;
	}

	encryptedPinBlock = utils::convertHexToASCII(encryptedPB, 8);
	LOGF_TRACE("--enterAndEncryptPIN-- return[%d]", SUCCESS);
	return SUCCESS;

}


SecurityManager::SECURITY_RESULT SecurityManager::encryptData(unsigned char* plainData, size_t plainDataLen, unsigned char* encryptedData, size_t* encryptedDataLen)
{
	com_verifone_seccmd::EncDecDataIV data;
	int result;
	uint8_t errCode=0;
	LOGF_TRACE("--encryptData-- currentHostId[%d]", this->currentHostId);
	if(this->currentHostId==0) return FAILURE;

	memset(&data, 0x00, sizeof(data));

	data.pInData = plainData;
	data.uiInLen = (unsigned long)plainDataLen;
	data.pOutData= encryptedData;
	data.uiOutLen = (unsigned long)encryptedDataLen;


    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_EncryptData(this->currentHostId, &data,&errCode, -1);
	//result = Sec_EncryptData(this->currentHostId, &data,&errCode, -1);
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	LOGF_TRACE("--encryptData-- Sec_EncryptData[%d]", result);
	if(result!=0) {
		LOGF_TRACE("encryptData result = %d   errCode = %d", result, errCode);
		return FAILURE;
	}

	*encryptedDataLen = data.uiOutLen;
	return SUCCESS;
}

SecurityManager::SECURITY_RESULT SecurityManager::encryptData(std::string plainString, std::string& encryptedString) {
	SECURITY_RESULT result;
	unsigned char* output;
	size_t outputLen = plainString.size() + (8-plainString.size()%8) + 1 ; //Encryption algo may add padding bytes (multiple of 8)
	LOGF_TRACE("--encryptData-- currentHostId[%d]", this->currentHostId);
	if(plainString.size()==0) return FAILURE;
	output = new unsigned char[outputLen];
	if(!output) return FAILURE;
	result = this->encryptData((unsigned char*)plainString.c_str(), plainString.size(), output, &outputLen);
	if(result==SUCCESS)	encryptedString = utils::convertHexToASCII(output, outputLen);
	delete[] output;
	return result;
}


SecurityManager::SECURITY_RESULT SecurityManager::decryptData(unsigned char* encryptedData, size_t encryptedDataLen, unsigned char* plainData, size_t* plainDataLen) {
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	com_verifone_seccmd::EncDecDataIV data;
	//EncDecDataIV data;
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	int result;
	uint8_t errCode=0;

	if(this->currentHostId==0) return FAILURE;

	memset(&data, 0x00, sizeof(data));

	data.pInData = encryptedData;
	data.uiInLen = (unsigned long)encryptedDataLen;
	data.pOutData= plainData;
	data.uiOutLen = (unsigned long)plainDataLen;

    //PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5
	result = com_verifone_seccmd::Sec_DecryptData(this->currentHostId, &data,&errCode, -1);
	//result = Sec_DecryptData(this->currentHostId, &data,&errCode, -1);
	//PGC-Engage_4.4.21 VOS: Se realiza actualizacion de ADK 4.7.5

	if(result!=0) {
		LOGF_TRACE("decryptData result = %d   errCode = %d", result, errCode);
		return FAILURE;
	}

	*plainDataLen = data.uiOutLen;
	return SUCCESS;
}

SecurityManager::SECURITY_RESULT SecurityManager::decryptData(std::string encryptedString, std::string& plainString) {
	SECURITY_RESULT result = FAILURE;
	unsigned char* input=NULL;
	unsigned char* output=NULL;
	char* output2=NULL;
	size_t inputLen = encryptedString.size()/2;
	size_t outputLen = encryptedString.size();


	if(encryptedString.size()==0) return FAILURE;

	output = new unsigned char[outputLen];
	if(!output) goto End;

	output2 = new char[outputLen+1];
	if(!output2) goto End;

	input = new unsigned char[inputLen];
	if(!input) goto End;

	utils::convertASCII2Hex(encryptedString, input, &inputLen);

	result = this->decryptData(input, inputLen, output, &outputLen);

	if(result==SUCCESS)	{
		memset(output2, 0, outputLen+1);
		strncpy(output2, (char*)output, outputLen);						// To remove any NULL inside std::string (padding chars used by algo)
		plainString.assign(output2);
	}

	result = SUCCESS;

End:

	if(input) delete[] input;
	if(output) delete[] output;
	if(output2) delete[] output2;
	return result;
}

