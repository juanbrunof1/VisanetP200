// related header --------------------------------------------------------------------------------------
#include "TMSProtocol.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <com/libcom.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
#include "../Application/Error.h"
#include "../Utils/utils.h"
#include "../TinyXML/tinyxml.h"

using namespace core;

void TMSProtocol::setParams(CommWrapper* commObject, std::string TPDU, std::string TID, size_t blockSize) {
	this->commObject = commObject;
	this->TPDU = TPDU;
	this->TID = TID;
	this->blockSize = blockSize;
	this->progressNotifier_CB = NULL;
	this->currentFileIdx = 0;
}

void TMSProtocol::addIgnoredFile(std::string fileName) {
	this->ignoredFiles.push_back(fileName);
}



TMSProtocol::TMS_PROT_RESULT TMSProtocol::run(ProgressNotifier_CB cb) {
	TMS_PROT_RESULT result = FAILURE;
	STR_FILE_INFO fileInfo;


	this->progressNotifier_CB = cb;

	fileInfo.fullName = "manifest.md5";
	fileInfo.size = 0;
	this->requestFile(&fileInfo);

	fileInfo.fullName = "manifest.xml";
	fileInfo.size = 0;
	this->requestFile(&fileInfo);

	if(!this->parseManifest()) {
		LOGF_TRACE("ERROR PARSING MANIFEST FILE");
		goto End;
	}
	for(int i=0; i<this->filesList.size(); i++) {
		this->currentFileIdx = i;
		bool found = false;
		for(int j=0; j<this->ignoredFiles.size(); j++) {
			if(this->ignoredFiles[j]==this->filesList[i]->shortName) {
				found = true;
				break;
			}
		}
		if(!found) {
			LOGF_TRACE("REQUESTING FILE ... %s", this->filesList[i]->fullName.c_str());
			this->requestFile(this->filesList[i]);
		}
	}
	this->closeSession();
	result = SUCCESS;

End:

	for(int i=0; i<this->filesList.size(); i++) {
		delete this->filesList[i];
	}

	this->filesList.clear();
	return result;
}

TMSProtocol::TMS_PROT_RESULT TMSProtocol::requestFile(STR_FILE_INFO* fileInfo) {
	unsigned char* buffer;
	size_t bufferOffset=0;
	size_t fileOffset=0;
	size_t readCount=0;
	FILE* receivedFile=NULL;
	std::string fileName = fileInfo->fullName.substr(fileInfo->fullName.find_last_of("/\\") + 1);
	float progress;
#ifndef _VRXEVO
	std::string receivedFileName="/tmp/"+fileName;
#else
	std::string receivedFileName=fileName;
#endif
	TMS_PROT_RESULT result = FAILURE;
	CommWrapper::COMM_RESULT comResult;
	unsigned char respTID[8+1];
	unsigned char respCode;
	unsigned short varLen;
	unsigned char* respFileName=NULL;
	unsigned char* respErrDesc=NULL;
	size_t respBlockSize;
	unsigned char hash[2];

	memset(hash, 0, 2);

	buffer = new unsigned char[this->blockSize+100];		// espacio payload + cabecera
	if(!buffer) goto End;

	receivedFile = fopen(receivedFileName.c_str(), "w+b");
	if(!receivedFile) goto End;

	while(1) {

		// Send requirement ---------------------------------------------------------------

		bufferOffset = 0;
		utils::convertASCII2BCD(this->TPDU, &buffer[bufferOffset]);
		bufferOffset+=5;

		buffer[bufferOffset]=0xF0;
		bufferOffset+=1;

		utils::convertASCII2BCD("0000", &buffer[bufferOffset]);
		bufferOffset+=2;

		memcpy(&buffer[bufferOffset], this->TID.c_str(), 8);
		bufferOffset+=8;

		buffer[bufferOffset]=hash[0];
		bufferOffset+=1;
		buffer[bufferOffset]=hash[1];
		bufferOffset+=1;

		buffer[bufferOffset] = (fileInfo->fullName.size() & 0x0000FF00) >> 8;
		bufferOffset+=1;
		buffer[bufferOffset] = fileInfo->fullName.size() & 0x000000FF;
		bufferOffset+=1;
		memcpy(&buffer[bufferOffset], fileInfo->fullName.c_str(), fileInfo->fullName.size());
		bufferOffset+=fileInfo->fullName.size();

		buffer[bufferOffset] = (fileOffset & 0xFF000000) >> 24;
		bufferOffset+=1;
		buffer[bufferOffset] = (fileOffset & 0x00FF0000) >> 16;
		bufferOffset+=1;
		buffer[bufferOffset] = (fileOffset & 0x0000FF00) >> 8;
		bufferOffset+=1;
		buffer[bufferOffset] = fileOffset & 0x000000FF;
		bufferOffset+=1;

		buffer[bufferOffset] = (this->blockSize & 0xFF000000) >> 24;
		bufferOffset+=1;
		buffer[bufferOffset] = (this->blockSize & 0x00FF0000) >> 16;
		bufferOffset+=1;
		buffer[bufferOffset] = (this->blockSize & 0x0000FF00) >> 8;
		bufferOffset+=1;
		buffer[bufferOffset] = this->blockSize & 0x000000FF;
		bufferOffset+=1;

		this->commObject->send(buffer, bufferOffset);

		// Get response -------------------------------------------------------------------

		memset(buffer, 0, this->blockSize+100);

		comResult = this->commObject->receive(buffer, this->blockSize+100, &readCount);
		if(comResult!=CommWrapper::SUCCESS) goto End;


		//LOGF_TRACE("RECIBIDO...");
		//LOGAPI_HEXDUMP_RAW_TRACE(buffer, readCount);

		if(readCount<24) goto End;	//TODO: Calcular long. mínima
		bufferOffset=5;				//skip tpdu?

		if(buffer[bufferOffset]!=0xF1) goto End;
		bufferOffset++;

		bufferOffset+=2;			//skip seq. number

		memset(respTID, 0, sizeof(respTID));
		memcpy(respTID, &buffer[bufferOffset], 8);
		bufferOffset+=8;

		hash[0]=buffer[bufferOffset];
		bufferOffset+=1;
		hash[1]=buffer[bufferOffset];
		bufferOffset+=1;

		varLen = 0;
		varLen = (buffer[bufferOffset] << 8) & 0x00FF;
		bufferOffset++;
		varLen += buffer[bufferOffset];
		bufferOffset++;

		if(varLen>0) {
			respFileName = new unsigned char[varLen+1];
			if(!respFileName) goto End;
			memset(respFileName, 0, varLen+1);
			memcpy(respFileName, &buffer[bufferOffset], varLen);
			bufferOffset+=varLen;
		}

		respCode = buffer[bufferOffset];
		bufferOffset++;

		varLen = 0;
		varLen = (buffer[bufferOffset] << 8) & 0x00FF;
		bufferOffset++;
		varLen += buffer[bufferOffset];
		bufferOffset++;

		if(varLen>0) {
			respErrDesc = new unsigned char[varLen+1];
			if(!respErrDesc) goto End;
			memset(respErrDesc, 0, varLen+1);
			memcpy(respErrDesc, &buffer[bufferOffset], varLen);
			bufferOffset+=varLen;
		}

		fileOffset = buffer[bufferOffset] << 24;
		bufferOffset++;
		fileOffset|= buffer[bufferOffset] << 16;
		bufferOffset++;
		fileOffset|= buffer[bufferOffset] << 8;
		bufferOffset++;
		fileOffset|= buffer[bufferOffset];
		bufferOffset++;

		respBlockSize = buffer[bufferOffset] << 24;
		bufferOffset++;
		respBlockSize|= buffer[bufferOffset] << 16;
		bufferOffset++;
		respBlockSize|= buffer[bufferOffset] << 8;
		bufferOffset++;
		respBlockSize|= buffer[bufferOffset];
		bufferOffset++;
/*
		LOGF_TRACE("TID = %s", respTID);
		LOGF_TRACE("FILENAME = %s", respFileName);
		LOGF_TRACE("CODE = %d", respCode);
		LOGF_TRACE("TEXT = %s", respErrDesc);
		LOGF_TRACE("OFFSET = %ld", fileOffset);
		LOGF_TRACE("BLKSIZE = %ld", respBlockSize);
		LOGF_TRACE("HASH = %02X%02X", hash[0], hash[1]);

*/

		if(this->progressNotifier_CB) {
			progress = 0;
			if(fileInfo->size>0) progress = (float)fileOffset / (float)fileInfo->size * 100;
 			this->progressNotifier_CB(fileInfo->shortName, (int)progress, this->currentFileIdx+1, this->filesList.size());
		}


		delete respFileName; respFileName=NULL;
		delete respErrDesc; respErrDesc=NULL;

		fwrite(&buffer[bufferOffset], 1, respBlockSize, receivedFile);
		fileOffset+= respBlockSize;

		if(respCode!=0) break;

	}

	result = SUCCESS;

End:
	if(buffer) delete buffer;
	if(respFileName) delete respFileName;
	if(respErrDesc) delete respErrDesc;
	if(receivedFile) fclose(receivedFile);
	return result;
}


TMSProtocol::TMS_PROT_RESULT TMSProtocol::closeSession() {
	unsigned char* buffer;
	size_t bufferOffset=0;
	size_t readCount=0;
	TMS_PROT_RESULT result = FAILURE;
	CommWrapper::COMM_RESULT comResult;

	buffer = new unsigned char[this->blockSize+100];		// espacio payload + cabecera
	if(!buffer) goto End;


	// Send requirement ---------------------------------------------------------------

	bufferOffset = 0;
	utils::convertASCII2BCD(this->TPDU, &buffer[bufferOffset]);
	bufferOffset+=5;

	buffer[bufferOffset]=0xF2;
	bufferOffset+=1;

	utils::convertASCII2BCD("0000", &buffer[bufferOffset]);
	bufferOffset+=2;

	memcpy(&buffer[bufferOffset], this->TID.c_str(), 8);
	bufferOffset+=8;

	buffer[bufferOffset] = 0;
	bufferOffset+=1;

	buffer[bufferOffset] = 0;
	bufferOffset+=1;
	buffer[bufferOffset] = 0;
	bufferOffset+=1;

	this->commObject->send(buffer, bufferOffset);

	// Get response -------------------------------------------------------------------

	memset(buffer, 0, this->blockSize+100);

	comResult = this->commObject->receive(buffer, this->blockSize+100, &readCount);
	if(comResult!=CommWrapper::SUCCESS) goto End;


	//LOGF_TRACE("RECIBIDO...");
	//LOGAPI_HEXDUMP_RAW_TRACE(buffer, readCount);
	result = SUCCESS;

End:
	if(buffer) delete buffer;
	return result;
}


bool TMSProtocol::parseManifest() {
	TiXmlDocument *xmlDoc = NULL;
	TiXmlElement* xmlElement=NULL;
	TiXmlElement* xmlElement2=NULL;
	TiXmlElement* xmlElement3=NULL;
	TiXmlElement* xmlElement4=NULL;
	bool result = false;
	STR_FILE_INFO* fileInfo;

	this->filesList.clear();

	xmlDoc = new TiXmlDocument();
#ifdef _VRXEVO
	xmlDoc->LoadFile("manifest.xml", TIXML_ENCODING_UTF8);
#else
	xmlDoc->LoadFile("/tmp/manifest.xml", TIXML_ENCODING_UTF8);
#endif

	xmlElement = xmlDoc->FirstChildElement("Applications");
	if(!xmlElement) {
		LOGF_TRACE("TAG APPLICATIONS NOT FOUND");
		goto End;
	}

	xmlElement2 = xmlElement->FirstChildElement("Application");
	while(1) {
		if(!xmlElement2) {
			LOGF_TRACE("TAG APPLICATION NOT FOUND");
			break;
		}
		else {
			LOGF_TRACE("TAG APPLICATION = %s", xmlElement2->Attribute("Title"));
		}

		xmlElement3 = xmlElement2->FirstChildElement("Files");
		if(!xmlElement3) continue;

		xmlElement4 = xmlElement3->FirstChildElement("File");
		while(1) {
			if(!xmlElement4) {
				LOGF_TRACE("TAG FILE NOT FOUND");
				break;
			}
			else {
				fileInfo = new STR_FILE_INFO();
				fileInfo->fullName = xmlElement4->Attribute("URL");
				fileInfo->shortName = fileInfo->fullName.substr(fileInfo->fullName.find_last_of("/\\") + 1);
				fileInfo->size = atol(xmlElement4->Attribute("Size"));
				this->filesList.push_back(fileInfo);
			}
			xmlElement4 = xmlElement4->NextSiblingElement();
		}


		xmlElement2 = xmlElement2->NextSiblingElement();
	}


	result = true;

End:
	if(xmlDoc) delete xmlDoc;
	return result;

}
