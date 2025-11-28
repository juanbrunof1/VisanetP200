/*
 * Response.cpp
 *
 *  Created on: 20/6/2017
 *      Author: ArielG3
 */

#include "Response.h"
#include "../Utils/Converter.h"
#include <Utils/utils.h>
#include <memory>
#include <stdlib.h>
#include <cstdio>
#include <log/liblog.h>
#include <iostream>
#include <sstream>
#include <string>

Response::Response( ) {
	this->_index=0;
	_SENDBUF= NULL;
}

Response::~Response( ) { }

bool Response::packECRmsg(unsigned char *sendbuf, int index, TransactionData* td) {
	_SENDBUF = sendbuf;
	this->_index = index;
	bool result = true;

	switch (td->commandType) {
	case CMD_CONFIG:
		packECRhdr("\x43\x46\x30" );
		packDataCMDConfig(td);
		break;
	case CMD_CARD_REQUEST:
		packECRhdr("\x49\x45\x41");
		packDataCMDPromMessage(td);
		break;
	case CMD_ONLINE_TRANSACTION_STATUS:
		packECRhdr("\x49\x45\x31");
		packDataCMDOnlineTransactionStatus(td);
		break;
	case CMD_CARD_REMOVE:
		packECRhdr("\x52\x4d\x56");
		packDataCMDCardRemove(td);
		break;
	case CMD_PURCHASE_ITEM:
		packECRhdr("\x49\x54\x45");
		packDataCMDPurchaseItem(td);
		break;
	case CMD_INJECT_MASTER_KEY:
		packECRhdr("\x43\x00\x02");
		packDataCMDInjectMasterKey(td);
		break;
	case CMD_SIGNATURE:
		packECRhdr("\x46\x49\x52");
		packDataCMDSignature(td);
		break;
	case CMD_EDIT_CONFIG:
		packECRhdr("\x43\x46\x47");
		packDataCMDEditConfig(td);
		break;
	case CMD_DSP:
		packECRhdr("\x44\x53\x50");
		packDataCMDDSP(td);
		break;
	case CMD_RDR:
		packECRhdr("\x52\x44\x52");
		packDataCMDRDR(td);
		break;
	default:
		packECRhdr("\x43\x4E\x46"); //CMD NOT FOUND
		result = false;
	}

	packECReot(4); //TODO Calcular este indice
	return true;
}

bool Response::packECReot( int indexData ) {
    unsigned char ucLRC;

    if (_SENDBUF == NULL) return false;

    _SENDBUF[0] = STX;

    //ETX
    memcpy(_SENDBUF + _index, "\x03", 1);
    _index+=1;
    LOGF_TRACE("_index = %d", _index);

    int dataLength = _index - 7;
    LOGF_TRACE("dataLength = %d", dataLength);

    if(dataLength > 255){
    	memcpy(_SENDBUF + indexData, Converter::DecimalToHex(dataLength).c_str(), 2);
    }
    else{
    	memcpy(_SENDBUF + indexData + 1, Converter::DecimalToHex(dataLength).c_str(), 1);
    }

    ucLRC = core::utils::calculateLRC(_SENDBUF + 1, dataLength + 6);
    _SENDBUF[7 + dataLength] = ucLRC;

    return true;
}


bool Response::packECRhdr( char* bufHDR ) {
	bool result = false;

	if(_index > 0 ){
		memcpy(_SENDBUF + _index, bufHDR, 3);
		_index +=3;

		memcpy(_SENDBUF + _index, "\x00\x00", 2);
		_index+=2;

		result = true;
	}
	return false;
}

void Response::packDataCMDPromMessage( TransactionData* td ) {
	LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>RESPONSE packDataCMDPromMessage EntryMode: %d", (int)td->entryMode);

	switch(td->entryMode){
		case TransactionData::ENTRY_MODE_MANUAL:
			packDataCMDPromMessageManual(td);
			break;
		case TransactionData::ENTRY_MODE_MSR:
		case TransactionData::ENTRY_MODE_FORCE_MSR:
			packDataCMDPromMessageBanda(td);
			break;
		case TransactionData::ENTRY_MODE_CHIP:
		case TransactionData::ENTRY_MODE_CTLS:
			packDataCMDPromMessageChipCTLS(td);
			break;
		case TransactionData::ENTRY_MODE_CTLS_MSR:
			packDataCMDPromMessageCTLSBanda(td);
			break;
		default:/*TimeOut in PresentCard*/
			packDataCMDPromMessageTimeout(td);
			break;
	}
}

void Response::packDataCMDPromMessageManual( TransactionData* td ) {
	std::string encPAN;
	encPAN = td->getTextVar("cardPAN");

	//MANUAL OK
	switch(td->getIntVar("codeStatus")){
		case 0x00:
			/*Code Status*/
			memcpy(_SENDBUF + _index, "\x08", 1);
			_index+=1;

			/*Información del Cryptograma*/
			memcpy(_SENDBUF + _index, "\x00", 1);
			_index+=1;

			/*Valor del Cryptograma*/
			memcpy(_SENDBUF + _index, "\x00\x00\x00\x00\x00\x00\x00\x00",8);
			_index+=8;

			/*Número de tarjeta enmascarado*/
			memcpy(_SENDBUF + _index, Converter::HexToAscii(maskPAN(td->getTextVar("nroCard"))).c_str(),10);
			_index+=10;

			/*Número de Tarjeta*/
			memcpy(_SENDBUF + _index, Converter::DecimalToHex((int)encPAN.size()).c_str(), 1);
			_index+=1;

			memcpy(_SENDBUF + _index,  encPAN.c_str(),encPAN.size());
			_index += ((int)encPAN.size());

			/*Número de Tarjeta */
			memcpy(_SENDBUF + _index, Converter::DecimalToHex((int)encPAN.size()).c_str() , 1);
			_index+=1;

			memcpy(_SENDBUF + _index,  encPAN.c_str(),encPAN.size());
			_index += ((int)encPAN.size());
			break;

		default:
			memcpy(_SENDBUF + _index,Converter::DecimalToHex(td->getIntVar("codeStatus")).c_str(), 1);
			_index+=1;
			break;
	}
}

void Response::packDataCMDPromMessageBanda(TransactionData* td ) {
	std::string encPAN;
	encPAN =  td->getTextVar("cardPAN");
	std::string track2;
	track2=td->getTextVar("cardtrack2");



	LOGF_TRACE("PACK _PAN = %s", Converter::AsciiToHex(encPAN).c_str());
	LOGF_TRACE("PACK TRK2 = %s",  Converter::AsciiToHex(track2).c_str());

		//BANDA OK
	 switch(td->getIntVar("codeStatus")){
		 case 0x00:
		 case 0x05:
			/*Code Status*/
			if (td->entryMode==td->ENTRY_MODE_FORCE_MSR){
				//Informacion recuperada por fallback
				memcpy(_SENDBUF + _index, "\x05", 1);
				_index+=1;
			}else{
				memcpy(_SENDBUF + _index, "\x06", 1);
				_index+=1;
				}

			/*Información del Cryptograma*/
			memcpy(_SENDBUF + _index, "\x00", 1);
			_index+=1;

			/*Valor del Cryptograma*/
			memcpy(_SENDBUF + _index, "\x00\x00\x00\x00\x00\x00\x00\x00",8);
			_index+=8;

			/*Número de tarjeta enmascarado*/
			memcpy(_SENDBUF + _index, Converter::HexToAscii(maskPAN(td->getTextVar("nroCard"))).c_str(),10);
			_index+=10;

			/*Número de Tarjeta*/
			//memcpy(_SENDBUF + _index, "\x10", 1);
			//_index+=1;

			memcpy(_SENDBUF + _index,  Converter::DecimalToHex((int)encPAN.size()).c_str(), 1);
			_index+=1;

			memcpy(_SENDBUF + _index,  encPAN.c_str(),encPAN.size());
			_index += ((int)encPAN.size());

			/*TRACK2DATA*/
			//memcpy(_SENDBUF + _index, "\x18", 1);
			memcpy(_SENDBUF + _index,  Converter::DecimalToHex((int)track2.size()).c_str(), 1);
			_index+=1;

			memcpy(_SENDBUF + _index,  track2.c_str(),track2.size());
			_index += ((int)track2.size());

			/*Nombre del Tarjeta Habiente*/
			LOGF_TRACE("EMV CARD NAME = %s", td->getTextVar("card_name").c_str());

			/*memcpy(_SENDBUF + _index, "\x50", 1);
			_index+=1;

			sprintf(temp, "%s",  td->getTextVar("card_name").c_str());
			memcpy(_SENDBUF + _index, temp, 80);
			_index += 80;*/

			memcpy(_SENDBUF + _index,  Converter::DecimalToHex((int)td->getTextVar("encMagCard").size()).c_str(), 1);
			_index+=1;

			memcpy(_SENDBUF + _index,  td->getTextVar("encMagCard").c_str(),td->getTextVar("encMagCard").size());
			_index += (int)td->getTextVar("encMagCard").size();

			memcpy(_SENDBUF + _index,  Converter::DecimalToHex((int)td->getTextVar("card_name").size()).c_str(), 1);
			_index+=1;

			memcpy(_SENDBUF + _index,  td->getTextVar("card_name").c_str(),td->getTextVar("card_name").size());
			_index += (int)td->getTextVar("card_name").size();
			break;

		 case 0x03:
		 case 0x07:
		 case 0x09:
		 case 0x99:
			 //Banda Error
			 if(td->entryMode==td->ENTRY_MODE_MSR){
				 memcpy(_SENDBUF + _index,Converter::DecimalToHex(td->getIntVar("codeStatus")).c_str(), 1);
				 _index+=1;
			 }
			 break;
		 }


}

void Response::packDataCMDPromMessageChipCTLS(TransactionData* td ) {
	std::string encPAN;
	encPAN = td->getTextVar("cardPAN");
	std::string track2;
	track2=td->getTextVar("cardtrack2");
	char temp[81]= {0};
	std::string cryptInfo;
	int f55DataLength;

	switch (td->getIntVar("codeStatus")) {
		case 0x00:
			/*Code Status*/
			if (td->entryMode == td->ENTRY_MODE_CTLS)
				memcpy(_SENDBUF + _index, "\x16", 1);
			else
				memcpy(_SENDBUF + _index, "\x00", 1);

			_index += 1;

			/*Información del Cryptograma*/
			if (td->getIntVar("statusTransaction") == 1) {
				cryptInfo = "00";
				memcpy(_SENDBUF + _index, "\x00", 1);
				_index += 1;
			} else {
				//memcpy(_SENDBUF + _index, "\x80", 1);
				cryptInfo = td->getTextVar("F27"); ;
				memcpy(_SENDBUF + _index, Converter::HexToAscii(cryptInfo).c_str(), 1);
				_index += 1;
			}

			LOGF_TRACE("CRIPTOGRAMA %s", cryptInfo.c_str());

			/*Valor del Cryptograma*/
			if (td->entryMode == td->ENTRY_MODE_CHIP) {
				memcpy(_SENDBUF + _index, Converter::HexToAscii(td->getTextVar("F26")).c_str(), 8);
			} else {
				memcpy(_SENDBUF + _index, "\x00\x00\x00\x00\x00\x00\x00\x00", 8);
			}
			_index += 8;

			/*Número de tarjeta enmascarado*/
			memcpy(_SENDBUF + _index,Converter::HexToAscii(maskPAN(td->getTextVar("nroCard"))).c_str(), (int) maskPAN(td->getTextVar("nroCard")).size() / 2);
			_index += (int) maskPAN(td->getTextVar("nroCard")).size() / 2;

			/*Número de Tarjeta*/
			memcpy(_SENDBUF + _index,Converter::DecimalToHex((int) encPAN.size()).c_str(), 1);
			_index += 1;

			memcpy(_SENDBUF + _index, encPAN.c_str(), encPAN.size());
			_index += ((int) encPAN.size());

			/*TRACK2DATA*/
			memcpy(_SENDBUF + _index,Converter::DecimalToHex((int) track2.size()).c_str(), 1);
			_index += 1;

			memcpy(_SENDBUF + _index, track2.c_str(), track2.size());
			_index += (int) track2.size();

			/*Nombre del Tarjeta Habiente*/
			sprintf(temp, "%s",Converter::HexToAscii(td->getTextVar("card_name")).c_str()); //LONGITUD 80 OJO
			memcpy(_SENDBUF + _index, temp, Converter::HexToAscii(td->getTextVar("card_name")).size());
			_index += 81;

			/*TVR*/
			memcpy(_SENDBUF + _index, "\x00\x00\x00\x00\x00", 5);
			_index += 5;

			LOGF_TRACE("Tvr:len: %d", _index);
			//	LOGAPI_HEXDUMP_RAW_TRACE((char*)_SENDBUF, _index);

			/*CVM DATA*/
			//memcpy(_SENDBUF + _index,"\x00", 1);
			memcpy(_SENDBUF + _index, Converter::DecimalToHex(td->getIntVar("CVMdata")).c_str(), 1);
			_index += 1;

			/*PINBLOCK (No aplica)*/
			memcpy(_SENDBUF + _index, "\x00\x00\x00\x00\x00\x00\x00\x00", 8);
			_index += 8;

			memcpy(_SENDBUF + _index, "\x00\x00", 2);
			f55DataLength = (int) td->getTextVar("F55").size();
			
            // Patricia Gutierrez 03Dic19           		
		    LOGF_TRACE("----------f55DataLength = %d", f55DataLength);
		    // Patricia Gutierrez 03Dic19
					
			
			if (f55DataLength > 255) {
				memcpy(_SENDBUF + _index, Converter::DecimalToHex(f55DataLength).c_str(), 2);
			} else {
				memcpy(_SENDBUF + _index + 1, Converter::DecimalToHex(f55DataLength).c_str(), 1);
			}
			_index += 2;

			memcpy(_SENDBUF + _index, td->getTextVar("F55").c_str(), td->getTextVar("F55").size());
			_index += td->getTextVar("F55").size();			

			/*AID*/
			memcpy(_SENDBUF + _index, "\x4F", 1);
			_index += 1;

			if (td->entryMode == td->ENTRY_MODE_CTLS) {
				memcpy(_SENDBUF + _index,Converter::DecimalToHex((int) td->getTextVar("F06").size()).c_str(), 1);
				_index += 1;
				memcpy(_SENDBUF + _index, td->getTextVar("F06").c_str(), td->getTextVar("F06").size());
				_index += (int) td->getTextVar("F06").size();
			} else {
				memcpy(_SENDBUF + _index,Converter::DecimalToHex((int) td->getTextVar("F06").size() / 2).c_str(), 1);
				_index += 1;
				memcpy(_SENDBUF + _index, Converter::HexToAscii(td->getTextVar("F06").c_str()).c_str(),td->getTextVar("F06").size());
				_index += (int) td->getTextVar("F06").size() / 2;
			}

			/*APPLICATION LABEL*/
			memcpy(_SENDBUF + _index, "\x50", 1);
			_index += 1;

			if (td->entryMode == td->ENTRY_MODE_CTLS) {
				memcpy(_SENDBUF + _index, "\x00", 1);
				_index += 1;
			} else {
				memcpy(_SENDBUF + _index,Converter::DecimalToHex((int) td->getTextVar("F50").size() / 2).c_str(), 1);
				_index += 1;

				memcpy(_SENDBUF + _index,Converter::HexToAscii(td->getTextVar("F50")).c_str(),td->getTextVar("F50").size());
				_index += (int) td->getTextVar("F50").size() / 2;
			}

			/*TSI*/
			if (!td->getTextVar("TSI").empty() && td->getTextVar("TSI") != "0000") {
				memcpy(_SENDBUF + _index, "\x9B", 1);
				_index += 1;

				std::string hexTSI = Converter::HexToAscii(td->getTextVar("TSI"));
				memcpy(_SENDBUF + _index, Converter::DecimalToHex(hexTSI.size()).c_str(), 1);
				_index += 1;

				memcpy(_SENDBUF + _index, hexTSI.c_str(), hexTSI.size());
				_index += hexTSI.size();
			}


			if (td->entryMode == td->ENTRY_MODE_CHIP) {
				/*Only Send TAC If Transactions Is Aproved 80 or 82 Cryptogram Value*/
				if (cryptInfo != "80" && cryptInfo != "82"){
					/*TAC*/
					std::string hexTAC = Converter::HexToAscii(td->getTextVar("TAC"));
					memcpy(_SENDBUF + _index, hexTAC.c_str(), hexTAC.size());
					_index += hexTAC.size();
				}
				/*IAC*/
				/*if(!td->getTextVar("IAC").empty() && td->getTextVar("IAC") != "0000000000"){
				 std::string hexIAC = Converter::HexToAscii(td->getTextVar("IAC"));
				 memcpy(_SENDBUF + _index, hexIAC.c_str(), hexIAC.size());
				 _index += hexIAC.size();
				 }*/
			}

			LOGF_TRACE("----------noCVM = %d", td->getIntVar("noCVM"));
			LOGF_TRACE("----------noCVM = %s", Converter::DecimalToHex(td->getIntVar("noCVM")).c_str());
			
			/*NO CVM*/
			memcpy(_SENDBUF + _index, Converter::DecimalToHex(td->getIntVar("noCVM")).c_str(), 1);
			_index += 1;
			break;

		case 0x95:
		case 0x99:
		case 0x03:
			memcpy(_SENDBUF + _index,Converter::DecimalToHex(td->getIntVar("codeStatus")).c_str(), 1);
			_index += 1;
			break;
		default:
			memcpy(_SENDBUF + _index, Converter::DecimalToHex(0x02).c_str(), 1);
			_index += 1;
			break;
		}



}

void Response::packDataCMDPromMessageTimeout( TransactionData* td ) {
	//timeout
	LOGF_TRACE("RESPONSE packDataCMDPromMessageTimeout %d " , td->getIntVar("codeStatus"));

	if (td->getIntVar("codeStatus")!=0){
		/*Code Status*/
		memcpy(_SENDBUF + _index,Converter::DecimalToHex(td->getIntVar("codeStatus")).c_str(), 1);
		_index+=1;
	}
}

void Response::packDataCMDPromMessageCTLSBanda( TransactionData* td ) {
	LOGF_TRACE("RESPONSE packDataCMDPromMessageCTLSBanda");
	memcpy(_SENDBUF + _index, "\x95", 1);
	_index+=1;
}



void Response::packDataCMDConfig( TransactionData* td ) {

	//MSG = STX + CMD + LEN + DATA + ETX + LRC
	//DATA = STATUS(1BCD) + SERIAL_NUMBER(7HEX) + APP_NAME(20AN)

	LOGF_TRACE("CFO_RESPONSE_P1 = %s",td->getTextVar("CFO_RESPONSE_P1").c_str());
	memcpy(_SENDBUF + _index, td->getTextVar("CFO_RESPONSE_P1").c_str(), 1);
	_index+=1;

	LOGF_TRACE("CFO_RESPONSE_P2 = %s",td->getTextVar("CFO_RESPONSE_P2").c_str());
	memcpy(_SENDBUF + _index, td->getTextVar("CFO_RESPONSE_P2").c_str(), 7);
	_index+=7;

	LOGF_TRACE("CFO_RESPONSE_P3 = %s",td->getTextVar("CFO_RESPONSE_P3").c_str());
	memcpy(_SENDBUF + _index, td->getTextVar("CFO_RESPONSE_P3").c_str(), 8);
	_index+=20;
}

void Response::packDataCMDOnlineTransactionStatus( TransactionData* td ) {
	switch(td->getIntVar("IE1_RESPONSE_P4")){
		case 0x00:
			memcpy(_SENDBUF + _index, Converter::DecimalToHex(Converter::HexToBit("00").to_ulong()).c_str() , 1);
			_index+=1;

			memcpy(_SENDBUF + _index, Converter::HexToAscii(td->getTextVar("IE1_RESPONSE_P5")).c_str(), 1);
			_index+=1;

			memcpy(_SENDBUF + _index, Converter::HexToAscii(td->getTextVar("IE1_RESPONSE_P6").c_str()).c_str(), 8);
			_index+=8;

			memcpy(_SENDBUF + _index, Converter::HexToAscii(td->getTextVar("IE1_RESPONSE_P7").c_str()).c_str(), 5);
			_index+=5;

			memcpy(_SENDBUF + _index, td->getTextVar("IE1_RESPONSE_P8").c_str(), 1);
			_index+=1;

			memcpy(_SENDBUF + _index, td->getTextVar("IE1_RESPONSE_P9").c_str(), 32);
			_index+=32;
			break;

		default:
			memcpy(_SENDBUF + _index,Converter::DecimalToHex(td->getIntVar("IE1_RESPONSE_P4")).c_str(), 1);
			_index += 1;
			break;
	}
}

void Response::packDataCMDCardRemove( TransactionData* td ) {

	if(td->getIntVar("codeStatus") == 0x00)
			memcpy(_SENDBUF + _index, "\x00", 1);
	else
			memcpy(_SENDBUF + _index, "\x01", 1);

	_index+=1;

}

void Response::packDataCMDPurchaseItem( TransactionData* td ){

	memcpy(_SENDBUF + _index, td->getTextVar("ITE_RESPONSE").c_str(), 1);
	_index+=1;
}

void Response::packDataCMDInjectMasterKey( TransactionData* td ){
	memcpy(_SENDBUF + _index, td->getTextVar("C02_RESPONSE").c_str(), 1);
	_index+=1;
}

void Response::packDataCMDSignature( TransactionData* td ){
	memcpy(_SENDBUF + _index, Converter::DecimalToHex(td->getIntVar("FIR_RESPONSE_P4")).c_str(), 1);
	_index+=1;

	if(!td->getTextVar("FIR_RESPONSE_P5").empty()){
		memcpy(_SENDBUF + _index, td->getTextVar("FIR_RESPONSE_P5").c_str(), td->getTextVar("FIR_RESPONSE_P5").size());
		_index+= (int)td->getTextVar("FIR_RESPONSE_P5").size();
	}
}

void Response::packDataCMDEditConfig( TransactionData* td ) {
	memcpy(_SENDBUF + _index, td->getTextVar("CFG_RESPONSE").c_str(), 1);
	_index+=1;
}

void Response::packDataCMDDSP( TransactionData* td ) {
	std::string result = td->getTextVar("DSP_RESPONSE");
	if(result.empty())
		memcpy(_SENDBUF + _index, "\x01", 1);
	else
		memcpy(_SENDBUF + _index, result.c_str(), 1);
	_index+=1;

}

std::string Response::maskPAN(std::string PAN) {
	std::string result;
	const char* auxPAN = PAN.c_str();

	for (int i = 0 ; i <  PAN.size(); i++) {
		if (i > 5 && i < 12){
			result = result + "A";
		}
		else{
			result = result + auxPAN[i];
		}
	}

	if (PAN.size() <= 16){
		for (int i = 0 ; i <  4; i++) {
				result = result + "F";
		}
	}
	else{
		for (int i = 0 ; i <  2; i++) {
				result = result + "F";
			}
	}

	return result;
}

void Response::packDataCMDRDR( TransactionData* td ) {
	std::string rawTracks = td->getTextVar("RAW_TRACKS");
	LOGF_TRACE("RAW TRACKS = %s", rawTracks.c_str());

	memcpy(_SENDBUF + _index,Converter::DecimalToHex(td->getIntVar("codeStatus")).c_str(), 1);
	_index+=1;

	memcpy(_SENDBUF + _index, rawTracks.c_str(), rawTracks.length());
	_index+=rawTracks.length();


}
