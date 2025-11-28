/*
 * TripleDes.cpp
 *
 *  Created on: 27/7/2017
 *      Author: ArielG3
 */

#include "TripleDes.h"
#include "cutil.h"
//jbf tempo #include <svcsec.h>
#include <svcsec.h>
//#include <svcsec_api.h>
#include <log/liblog.h>
#include <sec/libseccmd.h>
#include <stdio.h>
#include <string.h>
#define BUFF_OUT_SIZE 1024

int encryptDataVN(std::string data, std::string& encrypted)
{
	uint8_t errCode=0;
	int ret = 0;

	std::vector<uint8_t> buff_in = hex2bin(data);
	uint8_t buff_out[BUFF_OUT_SIZE] = { };
	unsigned int outLen = 0;
	LOGF_TRACE("--encryptDataVN-- ");
	for (int i = 0; i < buff_in.size(); i += 8 ) {
		//com_verifone_seccmd::EncDecDataIV enc_dec_data;
		com_verifone_seccmd::EncDecData enc_dec_data;
//		std::vector<uint8_t> buff_in_block8;
//		std::copy(buff_in.begin() + i, buff_in.begin() + i + 8, buff_in_block8.begin());
//		uint8_t buff_out_block8[BUFF_OUT_SIZE] = { };
//		enc_dec_data.pInData = & buff_out_block8[0];
//		enc_dec_data.uiInLen = 8;
//		enc_dec_data.pOutData = buff_out;
//		enc_dec_data.uiOutLen = BUFF_OUT_SIZE;
//		enc_dec_data.IV = NULL;
//		enc_dec_data.uiIVLen  = 0;
		enc_dec_data.pInData = & buff_in[i];
		enc_dec_data.uiInLen = (i + 8 > buff_in.size()) ? buff_in.size() - i : 8;
		enc_dec_data.pOutData = buff_out + i;
		enc_dec_data.uiOutLen = BUFF_OUT_SIZE;
		enc_dec_data.stan = NULL;
		enc_dec_data.tid = NULL;
		//enc_dec_data.IV = NULL;
		//enc_dec_data.uiIVLen  = 0;

		com_verifone_seccmd::Ksn incKSN;
		memset(incKSN.KSN, 0x00, KSN_SIZE);

		//LOGF_TRACE("DATOS EN BLOQUE DE 8: %s", (char *)enc_dec_data.pInData );
//		LOGAPI_HEXDUMP_RAW_TRACE((char*)buff_out_block8, 8);


		//int Sec_EncryptData(u_char EncD_HostId, u_char EncD_EncMode, EncDecData *pData, uint8_t *errCode, long timeout = DEFAULT_COMM_TIMEOUT);
		ret = com_verifone_seccmd::Sec_EncryptData(1, 0, &enc_dec_data, &errCode, 5000);
		//ret = com_verifone_seccmd::Sec_EncryptData(1, & enc_dec_data, & incKSN, & errCode, -1);
		//int status = com_verifone_seccmd::Sec_EncryptData(1, &enc_dec_data,&errCode, -1);
		LOGF_TRACE("--encryptDataVN-- Sec_EncryptData ret[%d]", ret);
		LOGAPI_HEXDUMP_RAW_TRACE((char*)enc_dec_data.pOutData, 8);
		outLen += enc_dec_data.uiOutLen;
	}

	encrypted = bin2hex_array(buff_out, outLen) ;
	LOGF_TRACE("--encryptDataVN-- ret[%d]", ret);
	return ret;
}

void convertASCII2Hex(std::string value, unsigned char* output, size_t* len)
{
	char ch;
	int offset=0;

	for(int i=0; i<value.size(); i++) {
		ch = value[i];
		if(!isdigit(value[i])) {
			switch(value[i]) {
				case 'a':case 'A':
					ch=0x0a;
					break;
				case 'b':case 'B':
					ch=0x0b;
					break;
				case 'c':case 'C':
					ch=0x0c;
					break;
				case 'd':case 'D':
					ch=0x0d;
					break;
				case 'e':case 'E':
					ch=0x0e;
					break;
				case 'f':case 'F':
					ch=0x0f;
					break;
			}
		}

		if(i%2==0){
			output[offset] = ((ch<<4) & 0xf0);
		}
		else {
			output[offset] |= (ch & 0x0f);
			offset++;
		}
	}
	*len = offset;
}

int EncryptDataVN(std::string data, std::string& encrypted)
{
	uint8_t inLen =  data.size();
	uint8_t outLen;
	size_t len1;
	unsigned char pInputData[1024] = {0};
	unsigned char pOutData[1024] = {0};
	unsigned char data_buf_in[1024] = {0};
	unsigned char data_buf_out[1024] = {0};
	unsigned char buffer1[1024];
	int flag = 1;
	unsigned char IVData[8];
	uint8_t IVLen = 8;
	com_verifone_seccmd::EncDecDataIV Data;
	uint8_t errCode=0;
	int inResult;
	//std::vector<uint8_t> buff_in = hex2bin(data);
	//inLen = len1;
	convertASCII2Hex(data.c_str(), buffer1, &len1);
	inLen = len1;
	memcpy(pInputData, buffer1, inLen);
	LOGF_TRACE("--EncryptDataVN-- inLen[%d]", inLen);

	memset(&Data, 0x00, sizeof(Data));
	memset(IVData, 0x00, sizeof(IVData));
	Data.pInData = data_buf_in;
	memcpy(Data.pInData, pInputData, inLen);
	Data.pInData = pInputData;

	Data.uiInLen = inLen;
	Data.pOutData= data_buf_out;
	Data.uiOutLen = 1024;
	if(IVLen == 0)
	{
		LOGF_TRACE("--EncryptDataVN-- IVLen = 0");
		Data.IV = NULL;
	}
	else
	{
		LOGF_TRACE("--EncryptDataVN-- IVLen != 0");
		Data.IV = IVData;
	}
	Data.uiIVLen  = IVLen;

	errCode=0;
	if ( flag == 1 )
	{ // encryption call
		inResult = Sec_EncryptData(1, &Data,&errCode, 5000);
		LOGF_TRACE("--EncryptDataVN-- Sec_EncryptData [ret[%x] errcode[%d] inp=res len ->-[%ld=%ld]", inResult, errCode, Data.uiInLen, Data.uiOutLen );

		LOGF_TRACE("-----Input Len=[%ld] Output Len=%ld]",Data.uiInLen, Data.uiOutLen );
		LOGF_TRACE("---- INPUT DATA--------");
		LOGAPI_HEXDUMP_RAW_TRACE((char*)Data.pInData, inLen);
		LOGF_TRACE("---- OUTPUT DATA--------");
		LOGAPI_HEXDUMP_RAW_TRACE((char*)Data.pOutData, (unsigned int )Data.uiOutLen);
	}
    LOGF_TRACE("-----Data encryption returned =%d", inResult);
    LOGF_TRACE("--EncryptDataVN-- uiOutLen[%d]", Data.uiOutLen);
    memcpy(pOutData, (unsigned char *)Data.pOutData, Data.uiOutLen);
	outLen= Data.uiOutLen;
	LOGF_TRACE("--EncryptDataVN-- outLen[%d]", outLen);
	LOGAPI_HEXDUMP_RAW_TRACE((char*)pOutData, outLen);
	LOGF_TRACE("--EncryptDataVN-- inResult[%d]", inResult);
	encrypted = bin2hex_array(pOutData, outLen) ;
	LOGF_TRACE("--EncryptDataVN-- inResult[%d]", inResult);
	return inResult;
}
