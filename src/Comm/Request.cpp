/*
 * Request.cpp
 *
 *  Created on: 16/6/2017
 *      Author: ArielG3
 */

#include "Request.h"
#include "CommandFactory.h"
#include "CommandTemplate.h"
#include "Field.h"
#include "FieldType.h"
#include "../Utils/Converter.h"

#include <memory>
#include <stdlib.h>
#include <cstdio>
#include <log/liblog.h>
#include <iostream>
#include <sstream>
#include <string>


Request::Request() {

	this->_factory = new CommandFactory();
	CommandTemplate * cmdCFO = new CommandTemplate("CFO");

	Field fieldSTX(1,"STX",HEX);
	Field fieldName(3,"Name",HEX);
	Field fieldLen(2,"Len",DEC);
	Field fieldETX(1,"ETX",HEX);
	Field fieldLRC(1,"LRC",HEX);

	Field fieldStatus(2,"Status",BSD);

	//cmdCFO->addField(fieldSTX);
	cmdCFO->addField(fieldName);
	cmdCFO->addField(fieldLen);
	cmdCFO->addField(2,"CFO_REQUEST_P1",HEX);
	cmdCFO->addField(3,"CFO_REQUEST_P2",HEX);
	cmdCFO->addField(5,"CFO_REQUEST_P3",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P4",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P5",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P6",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P7",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P8",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P9",HEX);
	cmdCFO->addField(6,"CFO_REQUEST_P10",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P11",HEX);
	cmdCFO->addField(16,"CFO_REQUEST_P12",HEX);
	cmdCFO->addField(16,"CFO_REQUEST_P13",HEX);
	cmdCFO->addField(16,"CFO_REQUEST_P14",HEX);
	cmdCFO->addField(16,"CFO_REQUEST_P15",HEX);
	cmdCFO->addField(32,"CFO_REQUEST_P16",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P17",HEX);
	cmdCFO->addField(1,"CFO_REQUEST_P18",BSD);
	cmdCFO->addField(30,"CFO_REQUEST_P19",HEX);
	//cmdCFO->addField(fieldETX);
	//cmdCFO->addField(fieldLRC);

	this->_factory->registerFactoryMethod(2, cmdCFO);

}

Request::~Request() {
	LOGF_TRACE("~Request1");
	delete this->_factory;
	LOGF_TRACE("~Request2");
}

int Request::unpackEcrHdr(unsigned char *recvbuf, int index, TransactionData* td) {

	recvbuf += index;
	index = 0;

	if ( memcmp(recvbuf + index, "\x43\x46\x30", 3) == 0 ) {
		LOGF_TRACE("CMD_CONFIG");
		td->commandType = CMD_CONFIG;
	}
	else if ( memcmp(recvbuf + index, "\x49\x45\x41", 3) == 0 )	{				// COMANDO "IEA"
		LOGF_TRACE("CMD_PROMP__REQUEST");
		td->commandType = CMD_CARD_REQUEST;
	}
	else if ( memcmp(recvbuf + index, "\x49\x45\x31", 3) == 0 )	{
		LOGF_TRACE("CMD_ONLINE_TRANSACTION_STATUS");
		td->commandType = CMD_ONLINE_TRANSACTION_STATUS;
	}
	else if ( memcmp(recvbuf + index, "\x52\x4d\x56", 3) == 0 )	{
		LOGF_TRACE("CMD_CARD_REMOVE");
		td->commandType = CMD_CARD_REMOVE;
	}
	else if(memcmp(recvbuf + index, "\x49\x54\x45", 3) == 0){
		LOGF_TRACE("CMD_PURCHASE_ITEM");
		td->commandType = CMD_PURCHASE_ITEM;
	}
	else if(memcmp(recvbuf + index, "\x43\x30\x32", 3) == 0){
		LOGF_TRACE("CMD_INJECT_MASTER_KEY");
		td->commandType = CMD_INJECT_MASTER_KEY;
	}
	else if(memcmp(recvbuf + index, "\x46\x49\x52", 3) == 0){
		LOGF_TRACE("CMD_SIGNATURE");
		td->commandType = CMD_SIGNATURE;
	}
	else if(memcmp(recvbuf + index, "\x43\x46\x47", 3) == 0){
		LOGF_TRACE("CMD_EDIT_CONFIG");
		td->commandType = CMD_EDIT_CONFIG;
	}
	else if(memcmp(recvbuf + index, "\x44\x53\x50", 3) == 0){
		LOGF_TRACE("CMD_DSP");
		td->commandType = CMD_DSP;
	}
	else if(memcmp(recvbuf + index, "\x52\x44\x52", 3) == 0){
		LOGF_TRACE("CMD_RDR");
		td->commandType = CMD_RDR;
	}
	else {
		LOGF_TRACE("CMD_NO_COMMAND");
		td->commandType = CMD_NO_COMMAND;
	}
	return td->commandType;
}

void Request::unpackFielDataMsg(unsigned char *recvbuf , int index, TransactionData* td )
{
	recvbuf += index;

	switch (td->commandType) {
		case CMD_CONFIG :
			unpackDataCMDConfig(recvbuf, index, td);
			break;
		case CMD_CARD_REQUEST :
			unpackDataCMDPrompMessage(recvbuf, index,  td);
			break;
		case CMD_ONLINE_TRANSACTION_STATUS :
			unpackDataCMDOnlineTransactionStatus(recvbuf, index,  td);
			break;
		case CMD_CARD_REMOVE :
			unpackDataCMDCardRemove(recvbuf, index,  td);
			break;
		case CMD_PURCHASE_ITEM :
			unpackDataCMDPurchaseItem(recvbuf, index,  td);
			break;
		case CMD_INJECT_MASTER_KEY :
			unpackDataCMDInjectMasterKey(recvbuf, index,  td);
			break;
		case CMD_SIGNATURE :
			unpackDataCMDSignature(recvbuf, index,  td);
			break;
		case CMD_EDIT_CONFIG :
			unpackDataCMDEditConfig(recvbuf, index,  td);
			break;
		case CMD_DSP :
			unpackDataCMDDSP(recvbuf, index,  td);
			break;
		case CMD_RDR :
			unpackDataCMDRDR(recvbuf, index,  td);
			break;
		default:
			break;
	}
}

void Request::unpackField( unsigned char *recvbuf, int index, TransactionData* td ){
	CommandTemplate *cmd = this->_factory->build(td->commandType);

	if(!cmd->getFields().empty()) {
		for(std::size_t i=0; i<cmd->getFields().size(); ++i) {
			std::string dato(&recvbuf[index], &recvbuf[index + cmd->getFields()[i].getLen()]);
			index += cmd->getFields()[i].getLen();
			td->setTextVar(cmd->getFields()[i].getName(), dato);
			LOGF_TRACE("Nombre del Field: %s >> Longitud: %d",cmd->getFields()[i].getName().c_str(), cmd->getFields()[i].getLen() );
			LOGAPI_HEXDUMP_RAW_TRACE((char*)dato.c_str(), dato.length());
		}
	}
}

void Request::unpackDataCMDConfig(unsigned char *recvbuf , int index, TransactionData* td)
{
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	LOGF_TRACE("LenghtDataField: %d *****", inlenghtDataField);

	index = 3;

	std::string dato1(&recvbuf[index], &recvbuf[index+2]);index+=2;
	LOGF_TRACE("DATO: %s*****", dato1.c_str());
	td->setTextVar("CFO_REQUEST_P1", dato1);

	std::string dato2(&recvbuf[index], &recvbuf[index+3]);index+=3;
	LOGF_TRACE("DATO: %s*****", dato2.c_str());
	td->setTextVar("CFO_REQUEST_P2", dato2);

	std::string dato3(&recvbuf[index], &recvbuf[index+5]);index+=5;
	LOGF_TRACE("DATO: %s*****", dato3.c_str());
	td->setTextVar("CFO_REQUEST_P3", dato3);

	std::string dato4(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato4.c_str());
	td->setTextVar("CFO_REQUEST_P4", dato4);
	td->configOptions  = Converter::HexToBit(Converter::AsciiToHex(dato4));

	std::string dato5(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato5.c_str());
	td->setTextVar("CFO_REQUEST_P5", dato5);

	std::string dato6(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato6.c_str());
	td->setTextVar("CFO_REQUEST_P6", dato6);

	std::string dato7(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato7.c_str());
	td->setTextVar("CFO_REQUEST_P7", dato7);

	std::string dato8(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato8.c_str());
	td->setTextVar("CFO_REQUEST_P8", dato8);

	std::string dato9(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato9.c_str());
	td->setTextVar("CFO_REQUEST_P9", dato9);

	std::string dato10(&recvbuf[index], &recvbuf[index+6]);index+=6;
	LOGF_TRACE("DATO: %s*****", dato10.c_str());
	td->setTextVar("CFO_REQUEST_P10", dato10);

	std::string dato11(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato11.c_str());
	td->setTextVar("CFO_REQUEST_P11", dato11);

	std::string dato12(&recvbuf[index], &recvbuf[index+16]);index+=16;
	LOGF_TRACE("DATO: %s*****", dato12.c_str());
	td->setTextVar("CFO_REQUEST_P12", dato12);

	std::string dato13(&recvbuf[index], &recvbuf[index+16]);index+=16;
	LOGF_TRACE("DATO: %s*****", dato13.c_str());
	td->setTextVar("CFO_REQUEST_P13", dato13);

	std::string dato14(&recvbuf[index], &recvbuf[index+16]);index+=16;
	LOGF_TRACE("DATO: %s*****", dato14.c_str());
	td->setTextVar("CFO_REQUEST_P14", dato14);

	std::string dato15(&recvbuf[index], &recvbuf[index+16]);index+=16;
	LOGF_TRACE("DATO: %s*****", dato15.c_str());
	td->setTextVar("CFO_REQUEST_P15", dato15);

	std::string dato16(&recvbuf[index], &recvbuf[index+32]);index+=32;
	LOGF_TRACE("DATO: %s*****", dato16.c_str());
	td->setTextVar("CFO_REQUEST_P16", dato16);

	std::string dato17(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("DATO: %s*****", dato17.c_str());
	td->setTextVar("CFO_REQUEST_P17", dato17);

	td->sentToHost=1;
}

void Request::unpackDataCMDPrompMessage(unsigned char *recvbuf , int index, TransactionData* td) {
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	td->tlvFields.clear();

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	LOGF_TRACE("*********Line %d, **********inlenghtDataField: %d**********************", __LINE__, inlenghtDataField);

//	LOGAPI_HEXDUMP_RAW_TRACE((char*)recvbuf, inlenghtDataField + 8);

	std::string dato1(&recvbuf[index], &recvbuf[index+32]);index+=32;
	LOGF_TRACE("Line %d, **********DATO: %s**********************", __LINE__, dato1.c_str());
	td->setTextVar("CMD_PrompMessage1", dato1);

	std::string dato2(&recvbuf[index], &recvbuf[index+7]);index+=7;
	td->setTextVar("CMD_PrompMessage2", Converter::AsciiToHex(dato2));
	LOGF_TRACE("Line %d, **********DATO FECHA: %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage2").c_str());

	std::string dato3(&recvbuf[index], &recvbuf[index+6]);index+=6;
	td->setTextVar("CMD_PrompMessage3", Converter::AsciiToHex(dato3).c_str());
	LOGF_TRACE("Line %d, **********DATO MONTO %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage3").c_str());

	std::string dato4(&recvbuf[index], &recvbuf[index+6]);index+=6;
	td->setTextVar("CMD_PrompMessage4",  Converter::AsciiToHex(dato4).c_str());
	LOGF_TRACE("Line %d, **********DATO Propina : %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage4").c_str());

	std::string dato5(&recvbuf[index], &recvbuf[index+1]);index+=1;
	td->setTextVar("CMD_PrompMessage5", Converter::AsciiToHex(dato5).c_str());
	LOGF_TRACE("Line %d, **********DATO Forzar Linea: %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage5").c_str());

	std::string dato6(&recvbuf[index], &recvbuf[index+1]);index+=1;
	td->setTextVar("CMD_PrompMessage6", Converter::AsciiToHex(dato6).c_str());
	LOGF_TRACE("Line %d, **********DATO Opciones de validacion: %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage6").c_str());

	std::string dato7(&recvbuf[index], &recvbuf[index+16]);index+=16;
	LOGF_TRACE("Line %d, **********LLAVE: %s**********************", __LINE__, Converter::AsciiToHex(dato7).c_str());
	td->setTextVar("CMD_PrompMessage7", dato7);

	std::string dato8(&recvbuf[index], &recvbuf[index+1]);index+=1;
	LOGF_TRACE("Line %d, **********INDICE: %s**********************", __LINE__, dato8.c_str());
	td->setTextVar("CMD_PrompMessage8", dato8);

	std::string dato9(&recvbuf[index], &recvbuf[index+14]);index+=14;
	LOGF_TRACE("Line %d, **********DATO: %s**********************", __LINE__, dato9.c_str());
	td->setTextVar("CMD_PrompMessage9", dato9);

	std::string datoAux(&recvbuf[index], &recvbuf[index+2]);index+=2;
	td->setTextVar("CMD_PrompMessageAux", Converter::AsciiToHex(datoAux).c_str());
	LOGF_TRACE("Line %d, **********DATO TVL: %s**********************", __LINE__, td->getTextVar("CMD_PrompMessageAux").c_str());

	//unsigned int tamVar = Converter::HexToDecimal(td->getTextVar("CMD_PrompMessageAux")) - 2;
	//LOGF_TRACE("Line %d, **********DATO - Tam Var: %d**********************", __LINE__, tamVar);

	//std::string dato10(&recvbuf[index], &recvbuf[index+tamVar]);index+=tamVar;
	//td->setTextVar("CMD_PrompMessage10", Converter::AsciiToHex(dato10).c_str());
	//LOGF_TRACE("Line %d, **********DATO TVL: %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage10").c_str());
	
	unsigned int tamVar = Converter::HexToDecimal(td->getTextVar("CMD_PrompMessageAux"));
	LOGF_TRACE("Line %d, **********DATO - Tam Var: %d**********************", __LINE__, tamVar);

	std::string dato10(&recvbuf[index], &recvbuf[index+tamVar]);index+=tamVar;
	td->setTextVar("CMD_PrompMessage10", Converter::AsciiToHex(dato10).c_str());
	LOGF_TRACE("Line %d, **********DATO TVL: %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage10").c_str());
	
	LOGF_TRACE("Line %d, **********TAGS**********************", __LINE__);
	std::string tlv = Converter::AsciiToHex(dato10);
	//int sizeInPairs = tlv.size() / 2;
	//LOGF_TRACE("sizeInPairs = %d", sizeInPairs);
	//for(std::size_t index = 0; index < sizeInPairs; index+=2){
	int sizeInPairs = tlv.size();
	LOGF_TRACE("sizeInPairs = %d", sizeInPairs);
	for(std::size_t index = 0; index < tlv.size(); index+=2){
		std::string tag = tlv.substr(index, 2);
		if(tag == "5f" || tag == "9f"){
			tag = tlv.substr(index,4);
			index +=2;
		}
		std::stringstream toHex;
		toHex << std::hex << tag;
		unsigned int tagValue = 0;
		toHex >> tagValue;
		LOGF_TRACE("TAG %s" , tag.c_str());
		td->tlvFields.push_back(tagValue);
	}
	
	// Added by Patricia Gutierrez 	
	//std::string tlv = Converter::AsciiToHex(dato10);
	//std::string tag = tlv.substr(index, 2);
	

//	Name                Description                      	Source          Format      Template    Tag     	Length      P/C				MY TAG
//	--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	Transaction 		Indicates the currency code			Terminal		n 3						5F2A		2			primitive		td->setTextVar("CMD_PrompMessage11", dato11);
//	Currency Code  		of the transaction according
//                      to ISO 4217
//	------------------------------------------------------------------------------------------------------------------------------------------
//	Terminal            Indicates the country of the    	Terminal		n 3						9F1A		2			primitive		td->setTextVar("CMD_PrompMessage12", dato12);
//	Country Code    	terminal, represented according 
//	                    to ISO 3166
//	------------------------------------------------------------------------------------------------------------------------------------------
//  - jbf -

	
    std::string datoAux1(&recvbuf[index], &recvbuf[index+1]);
	std::string aux = Converter::AsciiToHex(datoAux1);
	//LOGF_TRACE("Line %d, **********DATO TVL: %s**********************", __LINE__, td->getTextVar("CMD_PrompMessage10").c_str());
	LOGF_TRACE("TAG %s" , aux.c_str());
	
	if(aux[0] != 0x03)
	{
		std::string dato11(&recvbuf[index], &recvbuf[index+3]);index+=3;
		LOGF_TRACE("Line %d, *****DATO CODIGO PAIS: %s**********************", __LINE__, dato11.c_str());
		td->setTextVar("CMD_PrompMessage11", dato11);	
		
		std::string dato12(&recvbuf[index], &recvbuf[index+3]);index+=3;
		LOGF_TRACE("Line %d, ** DATO CODIGO MONEDA: %s**********************", __LINE__, dato12.c_str());
		td->setTextVar("CMD_PrompMessage12", dato12);	
		
		//unsigned int tamVar = Converter::HexToDecimal(td->getTextVar("CMD_PrompMessageAux"));
		//LOGF_TRACE("Line %d, **********DATO - Tam Var: %d**********************", __LINE__, tamVar);	
		
		std::string SymbolCurr="";
		for(std::size_t index2 = 0; index2 < 3; index2++){
				std::string aux2(&recvbuf[index], &recvbuf[index+1]);
				if(aux2 == "\x03"){
					break;					
				}
				else
				{
					std::string datoxx(&recvbuf[index], &recvbuf[index+1]);					
					//td->setTextVar("CMD_PrompMessage12", dato12);
                    SymbolCurr = SymbolCurr + datoxx;
                    LOGF_TRACE("Line %d, ** DATO CODIGO MONEDA: %s**********************", __LINE__, SymbolCurr.c_str());					
					index+=1;					
				}	
		}	

		std::string dato13 = SymbolCurr;
		LOGF_TRACE("Line %d, ***DATO SIMBOLO MONEDA: %s**********************", __LINE__, dato13.c_str());
		td->setTextVar("CMD_PrompMessage13", dato13);	
	}
	// Added by Patricia Gutierrez
	
}

void Request::unpackDataCMDOnlineTransactionStatus(unsigned char *recvbuf , int index, TransactionData* td)
{
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	index = 3;

//	LOGAPI_HEXDUMP_RAW_TRACE((char*)recvbuf, inlenghtDataField + 8);

	std::string data;
	data = std::string(&recvbuf[index], &recvbuf[index+1]);
	index+=1;
	td->setTextVar("IE1_REQUEST_P4", data);

	data = std::string(&recvbuf[index], &recvbuf[index+2]);
	index+=2;
	td->setTextVar("IE1_REQUEST_P5", data);

	data = std::string(&recvbuf[index], &recvbuf[index+6]);
	index+=6;
	td->setTextVar("IE1_REQUEST_P6", data);

	data = std::string(&recvbuf[index], &recvbuf[index+7]);
	index+=7;
	td->setTextVar("IE1_REQUEST_P7", data);


	data = std::string(&recvbuf[index], &recvbuf[index+32]);
	index+=32;
	td->setTextVar("IE1_REQUEST_P8", data);

	unsigned int length;
	data = std::string(&recvbuf[index], &recvbuf[index+2]);
	length = Converter::HexToDecimal(Converter::AsciiToHex(data));
	index+=2;
	data = std::string(&recvbuf[index], &recvbuf[index+length]);
	index+=length;
	td->setTextVar("IE1_REQUEST_P9", Converter::AsciiToHex(data));
	// here here here here here here here here here here here here here here here here here here here here here here here here here here here here here
	//LOGF_TRACE("Line %d, **********DATO TLV: %s**********************", __LINE__, td->getTextVar(").c_str());

	data = std::string(&recvbuf[index], &recvbuf[index+2]);
	length = Converter::HexToDecimal(Converter::AsciiToHex(data));
	index+=2;
	data = std::string(&recvbuf[index], &recvbuf[index+length]);
	index+=length;
	td->setTextVar("IE1_REQUEST_P10", Converter::AsciiToHex(data));
	LOGF_TRACE("Line %d, **********DATO ICC Resp HOST: %s**********************", __LINE__, td->getTextVar("IE1_REQUEST_P10").c_str());
}

void Request::unpackDataCMDCardRemove(unsigned char *recvbuf , int index, TransactionData* td)
{
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	index = 3;

	std::string dato1(&recvbuf[index], &recvbuf[index+inlenghtDataField]);index+=inlenghtDataField;
	td->setTextVar("CMD_CardRemove1", dato1);

}

void Request::unpackDataCMDPurchaseItem(unsigned char *recvbuf , int index, TransactionData* td)
{

	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	index = 3;

    LOGAPI_HEXDUMP_RAW_TRACE((char*)recvbuf, inlenghtDataField + 8);

	std::string itemData;
	itemData = std::string(&recvbuf[index], &recvbuf[index+inlenghtDataField]);
	td->setPurchaseItem(itemData);
}


void Request::unpackDataCMDInjectMasterKey(unsigned char *recvbuf , int index, TransactionData* td)
{
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	index = 3;

	std::string itemData;
	itemData = std::string(&recvbuf[index], &recvbuf[index+inlenghtDataField]);
	td->setTextVar("C02_REQUEST", itemData);

}


void Request::unpackDataCMDSignature(unsigned char *recvbuf , int index, TransactionData* td)
{
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	index = 3;

}



void Request::unpackDataCMDEditConfig(unsigned char *recvbuf , int index, TransactionData* td)
{
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	index = 3;

}

void Request::unpackDataCMDDSP(unsigned char *recvbuf , int index, TransactionData* td)
{
	unsigned int tout;
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	//LOGF_TRACE("*********Line %d, **********inlenghtDataField: %d**********************", __LINE__, inlenghtDataField);

	//TODO LAU
	//Utils::lenEOT(recvbuf)
	//if (index+largoDspMsg )

	index = 3;

	std::string data;
	data = std::string(&recvbuf[index], &recvbuf[index+1]);
	index+=1;
	td->setTextVar("DSP_BIT", Converter::AsciiToHex(data));

	std::string data1;
	data1 = std::string(&recvbuf[index], &recvbuf[index+1]);
	index+=1;
	tout = Converter::HexToDecimal(Converter::AsciiToHex(data1));
	td->setIntVar("DSP_TOUT", tout);

	std::string data2;
	int largoDspMsg = inlenghtDataField - 2;

	data2 = std::string(&recvbuf[index], &recvbuf[index+largoDspMsg]); index+=largoDspMsg;
	td->setTextVar("DSP_MESSAGE", data2);
	LOGF_TRACE("Line %d, **********DSP MSG: %s**********************", __LINE__, data2.c_str());
}


void Request::unpackDataCMDRDR(unsigned char *recvbuf , int index, TransactionData* td) {
	char lenghtDataField[5];
	int  inlenghtDataField= 0;

	memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
	sprintf(lenghtDataField,"%02x%02x",*(recvbuf + 1), *(recvbuf + 2) );

	inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
	LOGF_TRACE("*********Line %d, **********inlenghtDataField: %d**********************", __LINE__, inlenghtDataField);

//	LOGAPI_HEXDUMP_RAW_TRACE((char*)recvbuf, inlenghtDataField + 8);

	std::string dato1(&recvbuf[index], &recvbuf[index+inlenghtDataField]);index+=inlenghtDataField;
	LOGF_TRACE("Line %d, **********DATO: %s**********************", __LINE__, dato1.c_str());
	td->setTextVar("CMD_PrompMessage1", dato1);


}
