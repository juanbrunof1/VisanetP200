// related header --------------------------------------------------------------------------------------
#include "ISO8583Message.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
#include "ISO8583FieldDef.h"
#include "../Application/Error.h"

using namespace core;

/**
 *
 */
ISO8583Message::ISO8583Message() {
	memset(this->bitmap, 0, sizeof(this->bitmap));
	this->buildDefaultFieldsDefTable();
	disableReversal();
	this->isBatchUpload = false;
	this->isLastBatch = false;
}


/**
 *
 * @param priBitmap
 * @param secBitmap
 */
void ISO8583Message::setBitmap(unsigned char *priBitmap, unsigned char *secBitmap) {
	memcpy(&this->bitmap[0], priBitmap, 8);
	memcpy(&this->bitmap[8], secBitmap, 8);
}


/**
 *
 * @param tpdu
 */
void ISO8583Message::setTPDU(std::string tpdu) {
	this->tpdu = tpdu;
	this->setFieldValue(TPDU, tpdu);
}

/**
 *
 * @param msgType
 */
void ISO8583Message::setMsgType(std::string msgType) {
	this->msgType = msgType;
	this->setFieldValue(MSGTYPE, msgType);
}

/**
 *
 * @param bitNum
 * @return
 */
bool ISO8583Message::isFieldInBitmap (unsigned char bitNum) {
	bitNum--;  															// make zero based
	if(this->bitmap[ bitNum >> 3 ] & (0x01 << (7 - (bitNum % 8)))) return true;
	return false;
}

/**
 *
 * @param bitNum
 */
void ISO8583Message::resetFieldInBitmap(unsigned char bitNum) {
    bitNum--;															// make zero based
	bitmap[ bitNum >> 3 ] &= ~(0x01<< (7 - (bitNum % 8)));
}

/**
 *
 * @param bitNum
 */
void ISO8583Message::setFieldInBitmap(int bitNum) {
	if( bitNum < 1 || bitNum > 128)
		return;
	bitNum--;															// make zero based
	bitmap[ bitNum >> 3 ] |= (0x01<< (7-(bitNum % 8)));
}

/**
 *
 */
void ISO8583Message::buildDefaultFieldsDefTable() {
	this->fieldDefTable[B1_BITMAP] 			= ISO8583FieldDef(B1_BITMAP		,FFORMAT_NONE	,0		,"BITMAP");
	this->fieldDefTable[B2_PAN] 			= ISO8583FieldDef(B2_PAN		,LLVAR_BCD		,19		,"PAN");
	this->fieldDefTable[B3_PROC] 			= ISO8583FieldDef(B3_PROC		,FIXED_BCD		,6 		,"PROC");
	this->fieldDefTable[B4_TOTAM] 			= ISO8583FieldDef(B4_TOTAM		,FIXED_BCD		,12		,"TOTAM");
	this->fieldDefTable[B5_EMPTY] 			= ISO8583FieldDef(B5_EMPTY		,FIXED_BCD		,12);
	this->fieldDefTable[B6_EMPTY] 			= ISO8583FieldDef(B6_EMPTY		,FIXED_BCD		,12);
	this->fieldDefTable[B7_TIMESTAMP] 		= ISO8583FieldDef(B7_TIMESTAMP	,FIXED_BCD		,10		,"TIMESTAMP");
	this->fieldDefTable[B8_EMPTY] 			= ISO8583FieldDef(B8_EMPTY		,FIXED_BCD		,8);
	this->fieldDefTable[B9_EMPTY] 			= ISO8583FieldDef(B9_EMPTY		,FIXED_BCD		,8);
	this->fieldDefTable[B10_EMPTY] 			= ISO8583FieldDef(B10_EMPTY		,FIXED_BCD		,8);
	this->fieldDefTable[B11_STAN] 			= ISO8583FieldDef(B11_STAN		,FIXED_BCD		,6		,"STAN");
	this->fieldDefTable[B12_TIME] 			= ISO8583FieldDef(B12_TIME		,FIXED_BCD		,6		,"TIME");
	this->fieldDefTable[B13_DATE] 			= ISO8583FieldDef(B13_DATE		,FIXED_BCD		,4		,"DATE");
	this->fieldDefTable[B14_EXPD] 			= ISO8583FieldDef(B14_EXPD		,FIXED_BCD		,4		,"EXPD");
	this->fieldDefTable[B15_EMPTY] 			= ISO8583FieldDef(B15_EMPTY		,FIXED_BCD		,4);
	this->fieldDefTable[B16_EMPTY] 			= ISO8583FieldDef(B16_EMPTY		,FIXED_BCD		,4);
	this->fieldDefTable[B17_EMPTY] 			= ISO8583FieldDef(B17_EMPTY		,FIXED_BCD		,4);
	this->fieldDefTable[B18_EMPTY] 			= ISO8583FieldDef(B18_EMPTY		,FIXED_BCD		,4);
	this->fieldDefTable[B19_EMPTY] 			= ISO8583FieldDef(B19_EMPTY		,FIXED_BCD		,3);
	this->fieldDefTable[B20_EMPTY] 			= ISO8583FieldDef(B20_EMPTY		,FIXED_BCD		,3);
	this->fieldDefTable[B21_EMPTY] 			= ISO8583FieldDef(B21_EMPTY		,FIXED_BCD		,3);
	this->fieldDefTable[B22_POSE] 			= ISO8583FieldDef(B22_POSE		,FIXED_BCD		,4		,"POSE");
	this->fieldDefTable[B23_EMPTY] 			= ISO8583FieldDef(B23_EMPTY		,FIXED_BCD		,4);
	this->fieldDefTable[B24_NII] 			= ISO8583FieldDef(B24_NII		,FIXED_BCD		,4		,"NII");
	this->fieldDefTable[B25_POCC]			= ISO8583FieldDef(B25_POCC		,FIXED_BCD		,2		,"POCC");
	this->fieldDefTable[B26_EMPTY] 			= ISO8583FieldDef(B26_EMPTY		,FIXED_BCD		,2);
	this->fieldDefTable[B27_EMPTY] 			= ISO8583FieldDef(B27_EMPTY		,FIXED_BCD		,1);
	this->fieldDefTable[B28_EMPTY] 			= ISO8583FieldDef(B28_EMPTY		,FIXED_BCD		,8);
	this->fieldDefTable[B29_EMPTY] 			= ISO8583FieldDef(B29_EMPTY		,FIXED_BCD		,8);
	this->fieldDefTable[B30_EMPTY] 			= ISO8583FieldDef(B30_EMPTY		,FIXED_BCD		,8);
	this->fieldDefTable[B31_EMPTY] 			= ISO8583FieldDef(B31_EMPTY		,FIXED_BCD		,8);
	this->fieldDefTable[B32_EMPTY] 			= ISO8583FieldDef(B32_EMPTY		,LLVAR_BCD		,11);
	this->fieldDefTable[B33_EMPTY] 			= ISO8583FieldDef(B33_EMPTY		,LLVAR_BCD		,11);
	this->fieldDefTable[B34_EMPTY] 			= ISO8583FieldDef(B34_EMPTY		,LLVAR_BCD		,28);
	this->fieldDefTable[B35_TRK2] 			= ISO8583FieldDef(B35_TRK2		,LLVAR_TRACK	,37		,"TRK2");
	this->fieldDefTable[B36_EMPTY] 			= ISO8583FieldDef(B36_EMPTY		,FLLLVAR_ATTN	,104);
	this->fieldDefTable[B37_RRN] 			= ISO8583FieldDef(B37_RRN		,FIXED_AN		,12		,"RRN");
	this->fieldDefTable[B38_AUTH] 			= ISO8583FieldDef(B38_AUTH		,FIXED_AN		,6		,"AUTH");
	this->fieldDefTable[B39_RESP_CODE] 		= ISO8583FieldDef(B39_RESP_CODE	,FIXED_AN		,2		,"RESP");
	this->fieldDefTable[B40_EMPTY] 			= ISO8583FieldDef(B40_EMPTY		,FIXED_AN		,3);
	this->fieldDefTable[B41_TID] 			= ISO8583FieldDef(B41_TID		,FIXED_ANS		,8		,"TID");
	this->fieldDefTable[B42_ACCID] 			= ISO8583FieldDef(B42_ACCID		,FIXED_ANS		,15		,"ACCID");
	this->fieldDefTable[B43_ACCNAME] 		= ISO8583FieldDef(B43_ACCNAME	,FIXED_ANS		,40		,"ACCNAME");
	this->fieldDefTable[B44_RSPA] 			= ISO8583FieldDef(B44_RSPA		,LLVAR_ANS		,25		,"RSPA");
	this->fieldDefTable[B45_TRK1] 			= ISO8583FieldDef(B45_TRK1		,LLVAR_ANS		,76		,"TRK1");
	this->fieldDefTable[B46_EMPTY] 			= ISO8583FieldDef(B46_EMPTY		,LLLVAR_ANS		,999);
	this->fieldDefTable[B47_EMPTY] 			= ISO8583FieldDef(B47_EMPTY		,LLLVAR_ANS		,999);
	this->fieldDefTable[B48_PRIVA] 			= ISO8583FieldDef(B48_PRIVA		,LLLVAR_ANS		,999);
	this->fieldDefTable[B49_CURR] 			= ISO8583FieldDef(B49_CURR		,FIXED_AN		,3		,"CURR");
	this->fieldDefTable[B50_EMPTY] 			= ISO8583FieldDef(B50_EMPTY		,FIXED_AN		,3);
	this->fieldDefTable[B51_EMPTY] 			= ISO8583FieldDef(B51_EMPTY		,FIXED_AN		,3);
	this->fieldDefTable[B52_PIN] 			= ISO8583FieldDef(B52_PIN		,FIXED_HEX		,8		,"PIN");
	this->fieldDefTable[B53_SCI] 			= ISO8583FieldDef(B53_SCI		,FIXED_BCD		,16		,"SCI");
	this->fieldDefTable[B54_ADDAMT] 		= ISO8583FieldDef(B54_ADDAMT	,LLLVAR_AN		,120	,"ADDAMT");
	this->fieldDefTable[B55_ICC] 			= ISO8583FieldDef(B55_ICC		,LLLVAR_HEX		,255	,"ICC");
	this->fieldDefTable[B56_EMPTY] 			= ISO8583FieldDef(B56_EMPTY		,LLLVAR_ANS		,999);
	this->fieldDefTable[B57_EMPTY] 			= ISO8583FieldDef(B57_EMPTY		,LLLVAR_ANS		,999);
	this->fieldDefTable[B58_EMPTY] 			= ISO8583FieldDef(B58_EMPTY		,LLLVAR_ANS		,999);
	this->fieldDefTable[B59_EMPTY] 			= ISO8583FieldDef(B59_EMPTY		,LLLVAR_ANS		,999);
	this->fieldDefTable[B60_PRIVATE] 		= ISO8583FieldDef(B60_PRIVATE	,LLLVAR_ANS		,999);
	this->fieldDefTable[B61_PRIVATE] 		= ISO8583FieldDef(B61_PRIVATE	,LLLVAR_ANS		,999);
	this->fieldDefTable[B62_PRIVATE] 		= ISO8583FieldDef(B62_PRIVATE	,LLLVAR_ANS		,999);
	this->fieldDefTable[B63_PRIVATE] 		= ISO8583FieldDef(B63_PRIVATE	,LLLVAR_ANS		,999);
	this->fieldDefTable[B64_MAC]			= ISO8583FieldDef(B64_MAC		,FIXED_HEX		,8		,"MAC");
	this->fieldDefTable[B65_EMPTY] 			= ISO8583FieldDef(B65_EMPTY		,FFORMAT_NONE	,1);
	this->fieldDefTable[B66_EMPTY] 			= ISO8583FieldDef(B66_EMPTY		,FFORMAT_NONE	,1);
	this->fieldDefTable[B67_EMPTY] 			= ISO8583FieldDef(B67_EMPTY		,FFORMAT_NONE	,2);
	this->fieldDefTable[B68_EMPTY] 			= ISO8583FieldDef(B68_EMPTY		,FFORMAT_NONE	,3);
	this->fieldDefTable[B69_EMPTY] 			= ISO8583FieldDef(B69_EMPTY		,FFORMAT_NONE	,3);
	this->fieldDefTable[B70_EMPTY] 			= ISO8583FieldDef(B70_EMPTY		,FFORMAT_NONE	,3);
	this->fieldDefTable[B71_EMPTY] 			= ISO8583FieldDef(B71_EMPTY		,FFORMAT_NONE	,4);
	this->fieldDefTable[B72_EMPTY] 			= ISO8583FieldDef(B72_EMPTY		,FFORMAT_NONE	,4);
	this->fieldDefTable[B73_EMPTY] 			= ISO8583FieldDef(B73_EMPTY		,FFORMAT_NONE	,6);
	this->fieldDefTable[B74_EMPTY] 			= ISO8583FieldDef(B74_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B75_EMPTY] 			= ISO8583FieldDef(B75_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B76_EMPTY] 			= ISO8583FieldDef(B76_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B77_EMPTY] 			= ISO8583FieldDef(B77_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B78_EMPTY] 			= ISO8583FieldDef(B78_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B79_EMPTY] 			= ISO8583FieldDef(B79_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B80_EMPTY] 			= ISO8583FieldDef(B80_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B81_EMPTY] 			= ISO8583FieldDef(B81_EMPTY		,FFORMAT_NONE	,10);
	this->fieldDefTable[B82_EMPTY] 			= ISO8583FieldDef(B82_EMPTY		,FFORMAT_NONE	,12);
	this->fieldDefTable[B83_EMPTY] 			= ISO8583FieldDef(B83_EMPTY		,FFORMAT_NONE	,12);
	this->fieldDefTable[B84_EMPTY] 			= ISO8583FieldDef(B84_EMPTY		,FFORMAT_NONE	,12);
	this->fieldDefTable[B85_EMPTY] 			= ISO8583FieldDef(B85_EMPTY		,FFORMAT_NONE	,12);
	this->fieldDefTable[B86_EMPTY] 			= ISO8583FieldDef(B86_EMPTY		,FFORMAT_NONE	,16);
	this->fieldDefTable[B87_EMPTY] 			= ISO8583FieldDef(B87_EMPTY		,FFORMAT_NONE	,16);
	this->fieldDefTable[B88_EMPTY] 			= ISO8583FieldDef(B88_EMPTY		,FFORMAT_NONE	,16);
	this->fieldDefTable[B89_EMPTY] 			= ISO8583FieldDef(B89_EMPTY		,FFORMAT_NONE	,16);
	this->fieldDefTable[B90_EMPTY] 			= ISO8583FieldDef(B90_EMPTY		,FFORMAT_NONE	,42);
	this->fieldDefTable[B91_EMPTY] 			= ISO8583FieldDef(B91_EMPTY		,FFORMAT_NONE	,1);
	this->fieldDefTable[B92_EMPTY] 			= ISO8583FieldDef(B92_EMPTY		,FFORMAT_NONE	,2);
	this->fieldDefTable[B93_EMPTY] 			= ISO8583FieldDef(B93_EMPTY		,FFORMAT_NONE	,5);
	this->fieldDefTable[B94_EMPTY] 			= ISO8583FieldDef(B94_EMPTY		,FFORMAT_NONE	,7);
	this->fieldDefTable[B95_EMPTY] 			= ISO8583FieldDef(B95_EMPTY		,FFORMAT_NONE	,42);
	this->fieldDefTable[B96_EMPTY] 			= ISO8583FieldDef(B96_EMPTY		,FFORMAT_NONE	,64);
	this->fieldDefTable[B97_EMPTY] 			= ISO8583FieldDef(B97_EMPTY		,FFORMAT_NONE	,97);
	this->fieldDefTable[B98_EMPTY] 			= ISO8583FieldDef(B98_EMPTY		,FFORMAT_NONE	,25);
	this->fieldDefTable[B99_EMPTY] 			= ISO8583FieldDef(B99_EMPTY		,FFORMAT_NONE	,11);
	this->fieldDefTable[B100_EMPTY] 		= ISO8583FieldDef(B100_EMPTY	,FFORMAT_NONE	,11);
	this->fieldDefTable[B101_EMPTY] 		= ISO8583FieldDef(B101_EMPTY	,FFORMAT_NONE	,17);
	this->fieldDefTable[B102_EMPTY] 		= ISO8583FieldDef(B102_EMPTY	,FFORMAT_NONE	,28);
	this->fieldDefTable[B103_EMPTY] 		= ISO8583FieldDef(B103_EMPTY	,FFORMAT_NONE	,28);
	this->fieldDefTable[B104_EMPTY] 		= ISO8583FieldDef(B104_EMPTY	,FFORMAT_NONE	,100);
	this->fieldDefTable[B105_EMPTY] 		= ISO8583FieldDef(B105_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B106_EMPTY] 		= ISO8583FieldDef(B106_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B107_EMPTY] 		= ISO8583FieldDef(B107_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B108_EMPTY] 		= ISO8583FieldDef(B108_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B109_EMPTY] 		= ISO8583FieldDef(B109_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B110_EMPTY] 		= ISO8583FieldDef(B110_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B111_EMPTY] 		= ISO8583FieldDef(B111_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B112_EMPTY] 		= ISO8583FieldDef(B112_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B113_EMPTY] 		= ISO8583FieldDef(B113_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B114_EMPTY] 		= ISO8583FieldDef(B114_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B115_EMPTY] 		= ISO8583FieldDef(B115_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B116_EMPTY] 		= ISO8583FieldDef(B116_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B117_EMPTY] 		= ISO8583FieldDef(B117_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B118_EMPTY] 		= ISO8583FieldDef(B118_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B119_EMPTY] 		= ISO8583FieldDef(B119_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B120_EMPTY] 		= ISO8583FieldDef(B120_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B121_EMPTY] 		= ISO8583FieldDef(B121_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B122_EMPTY] 		= ISO8583FieldDef(B122_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B123_EMPTY] 		= ISO8583FieldDef(B123_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B124_EMPTY] 		= ISO8583FieldDef(B124_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B125_EMPTY] 		= ISO8583FieldDef(B125_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B126_EMPTY] 		= ISO8583FieldDef(B126_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B127_EMPTY] 		= ISO8583FieldDef(B127_EMPTY	,FFORMAT_NONE	,999);
	this->fieldDefTable[B128_EMPTY] 		= ISO8583FieldDef(B128_EMPTY	,FFORMAT_NONE	,64);
	this->fieldDefTable[TPDU] 				= ISO8583FieldDef(TPDU			,FIXED_BCD		,10		,"TPDU");
	this->fieldDefTable[MSGTYPE] 			= ISO8583FieldDef(MSGTYPE		,FIXED_BCD		,4		,"MSGTYPE");
	this->fieldDefTable[BITMAP] 			= ISO8583FieldDef(BITMAP		,FIXED_HEX		,8		,"BITMAP");
}

/**
 *
 * @param fieldID
 * @return
 */
ISO8583FieldDef* ISO8583Message::getFieldDef(ISO8583Bits fieldID) {
	std::map<ISO8583Bits, ISO8583FieldDef>::iterator it = this->fieldDefTable.find(fieldID);
	if (it!= this->fieldDefTable.end()) return &(it->second);
	return NULL;
}

/**
 *
 * @param fieldID
 * @param fieldDef
 * @return fieldID
 */
void ISO8583Message::setFieldDef(ISO8583Bits fieldID, ISO8583FieldDef fieldDef) {
	std::map<ISO8583Bits, ISO8583FieldDef>::iterator it = this->fieldDefTable.find(fieldID);
	if (it == this->fieldDefTable.end()) {
		LOGF_TRACE("Invalid fieldID=%d", fieldID);
		return;
	}
	this->fieldDefTable[fieldID] = fieldDef;
}


/**
 *
 * @return
 */
ISO8583Message::ISO8583_RESULT ISO8583Message::serialize(unsigned char **output, size_t *size) {
	int maxFields=64;
	int curByte=0;
	unsigned char bitMask=0x40;								// skip bitmap bit (0x80)
	unsigned char encodedField[500];
	size_t encodedFieldLen;
	size_t packetLen=0;

	this->packet.clear();

	if (bitmap[curByte] & 0x80)	maxFields = 128;


	// TPDU -----------------------------------------------------------------------------
	if(!this->encodeField(TPDU, encodedField, &encodedFieldLen)) {
		return FAILURE;
	}
	else {
		for(int j=0; j<encodedFieldLen; j++) {
			this->packet.push_back(encodedField[j]);
		}
		packetLen+=encodedFieldLen;
	}

	// MSGTYPE --------------------------------------------------------------------------
	if(!this->encodeField(MSGTYPE, encodedField, &encodedFieldLen)) {
		return FAILURE;
	}
	else {
		for(int j=0; j<encodedFieldLen; j++) {
			this->packet.push_back(encodedField[j]);
		}
		packetLen+=encodedFieldLen;
	}

	// BITMAP ---------------------------------------------------------------------------
	for(int j=0; j<maxFields/8; j++) {
		this->packet.push_back(this->bitmap[j]);
		packetLen++;
	}
	LOGF_TRACE("Field 1 - BITMAP1 - Encoding=[%02X%02X %02X%02X %02X%02X %02X%02X]",
		(unsigned char)bitmap[0], (unsigned char)bitmap[1],
		(unsigned char)bitmap[2], (unsigned char)bitmap[3],
		(unsigned char)bitmap[4], (unsigned char)bitmap[5],
		(unsigned char)bitmap[6], (unsigned char)bitmap[7] );

	if( maxFields > 64 ){
		LOGF_TRACE("Field 1 - BITMAP2 - Encoding=[%02X%02X %02X%02X %02X%02X %02X%02X]",
			(unsigned char)bitmap[8],  (unsigned char)bitmap[9],
			(unsigned char)bitmap[10], (unsigned char)bitmap[11],
			(unsigned char)bitmap[12], (unsigned char)bitmap[13],
			(unsigned char)bitmap[14], (unsigned char)bitmap[15] );
	}

	// Rest of fields -------------------------------------------------------------------
	for(int i=2; i<=maxFields; i++) {
		if(this->bitmap[curByte] & bitMask) {
			//LOGF_TRACE("BIT %d ENCENDIDO...", i);
			if(!this->encodeField((ISO8583Bits)i, encodedField, &encodedFieldLen)) {
				LOGF_TRACE("Error en encodeField");
				return FAILURE;
			}
			else {
				for(int j=0; j<encodedFieldLen; j++) {
					this->packet.push_back(encodedField[j]);
				}
				packetLen+=encodedFieldLen;
			}
		}

		bitMask = bitMask >> 1;

		if (bitMask == 0x00) {
			bitMask = 0x80;
			curByte++;
		}

	}

	*output = &this->packet[0];
	*size = packetLen;

	return SUCCESS;

}

/**
 *
 * @param input
 * @param size
 * @param useDefaultValidation checks MsgType, TID and Trace Number.
 * @return
 */
ISO8583Message::ISO8583_RESULT ISO8583Message::deserialize(unsigned char *input, size_t size, bool useDefaultValidation) {
	size_t len;
	int maxFields=64;
	int curByte=0;
	unsigned char bitMask=0x40;
	unsigned char *buffer=input;

	std::string origTID = this->getFieldValue(B41_TID);
	std::string origMsgType;
	std::string origTraceNumber;

	// Reset values from the outcoming message. Prepare fields for incoming message.
	this->fieldValues.clear();


	// TPDU -----------------------------------------------------------------------------
	if(!this->decodeField(TPDU, buffer, size-(buffer-input), &len)) {
		return FAILURE;
	}
	else {
		buffer+=len;
		if(buffer>input+size) {
			LOGF_TRACE("Overflow in unpack()");
			return FAILURE;
		}
	}


	// MSGTYPE --------------------------------------------------------------------------
	if(!this->decodeField(MSGTYPE, buffer, size-(buffer-input), &len)) {
		return FAILURE;
	}
	else {
		buffer+=len;
		if(buffer>input+size) {
			LOGF_TRACE("Overflow in unpack()");
			return FAILURE;
		}
	}

	// BITMAP ---------------------------------------------------------------------------

	// Primary
	memcpy(&this->bitmap[0], buffer, 8);
	buffer+=8;
	if(buffer>input+size) {
		LOGF_TRACE("Overflow in unpack()");
		return FAILURE;
	}
	LOGF_TRACE("Field 1 - BITMAP1 - Decoded=[%02X%02X %02X%02X %02X%02X %02X%02X]",
		(unsigned char)bitmap[0], (unsigned char)bitmap[1],
		(unsigned char)bitmap[2], (unsigned char)bitmap[3],
		(unsigned char)bitmap[4], (unsigned char)bitmap[5],
		(unsigned char)bitmap[6], (unsigned char)bitmap[7] );

	// Secondary
	if (bitmap[0] & 0x80) {
		maxFields=128;
		memcpy(&this->bitmap[8], buffer, 8);
		buffer+=8;
		if(buffer>input+size) {
			LOGF_TRACE("Overflow in unpack()");
			return FAILURE;
		}
		LOGF_TRACE("Field 1 - BITMAP2 - Decoded=[%02X%02X %02X%02X %02X%02X %02X%02X]",
			(unsigned char)bitmap[8],  (unsigned char)bitmap[9],
			(unsigned char)bitmap[10], (unsigned char)bitmap[11],
			(unsigned char)bitmap[12], (unsigned char)bitmap[13],
			(unsigned char)bitmap[14], (unsigned char)bitmap[15] );
	}

	// Rest of fields -------------------------------------------------------------------
	for(int i=2; i<=maxFields; i++) {
		if(this->bitmap[curByte] & bitMask) {
			//LOGF_TRACE("BIT %d ENCENDIDO...", i);
			if(!this->decodeField((ISO8583Bits)i, buffer, size-(buffer-input), &len)) {
				LOGF_TRACE("Error in decodeField");
				return FAILURE;
			}
			buffer+=len;
			if(buffer>input+size) {
				LOGF_TRACE("Overflow in unpack()");
				return FAILURE;
			}
		}

		bitMask = bitMask >> 1;

		if (bitMask == 0x00) {
			bitMask = 0x80;
			curByte++;
		}

	}

	if(useDefaultValidation) {
		if(this->getFieldValue(B41_TID)!=origTID) {
			//TODO setear error
			return FAILURE;
		}
	}

	return SUCCESS;
}


/**
 *
 * @param id
 * @param input
 * @param len
 * @return
 */
bool ISO8583Message::decodeField(ISO8583Bits id, unsigned char *input, size_t inputLen, size_t *len) {
	size_t length;
	std::string value;
	int varLen=0;
	char tmp[3];
	bool tooShort = false;
	bool tooLong = false;
	bool isOdd = false;
	ISO8583FieldEncoding encoding;
	ISO8583FieldDef *fieldDef = this->getFieldDef(id);
	if(!fieldDef) return false;

	length = fieldDef->getLen();
	encoding = fieldDef->getEncoding();

	switch(encoding) {
		case FIXED_BCD:
			if(length%2){
				length++;
				isOdd=true;
			}
			if(inputLen < (length/2)){
				tooShort = true;
				break;
			}
			length=length/2;
			for(int i=0; i<length; i++) {
				if( i>0 || !isOdd ) // ignore padding nibble
					value+= ((input[i]>>4) & 0x0f) + '0';
				value+= (input[i] & 0x0f) + '0';
			}
			break;

		case FIXED_AN:
		case FIXED_ANS:
			if(inputLen < length){
				tooShort = true;
				break;
			}
			for(int i=0; i<length; i++) {
				value+=input[i];
			}
			break;

		case LLVAR_BCD:
		case LLVAR_TRACK:
			varLen = ((input[0]>>4) & 0x0f) * 10;
			varLen += (input[0] & 0x0f);
			input++;
			inputLen--;
			if(inputLen*2 < varLen){
				tooShort = true;
				break;
			}
			if(length < varLen){
				tooLong = true;
				break;
			}
			if(varLen%2){
				varLen++;
				isOdd = true;
			}
			length = varLen/2;
			for(int i=0; i<length; i++) {
				if( encoding != LLVAR_BCD || i > 0 || !isOdd ) // BCD: ignore initial padding nibble
					value+= ((input[i]>>4) & 0x0f) + '0';
				if( (encoding == LLVAR_TRACK) && isOdd && (i == (length-1)))
					break; // TRACK: ignore final padding nibble
				value+= (input[i] & 0x0f) + '0';
			}
			length++;
			break;

		case LLVAR_HEX:
			if(inputLen < 1) {
				LOGF_TRACE("Field %d - Input too short to decode LLVAR length", id);
				return false;
			}
			varLen = ((input[0]>>4) & 0x0f) * 10;
			varLen += (input[0] & 0x0f);
			input+=1;
			inputLen-=1;
			if(inputLen < varLen){
				tooShort = true;
				break;
			}
			if(length < varLen){
				tooLong = true;
				break;
			}

			for(int i=0; i<varLen; i++) {
				sprintf( tmp, "%02X", input[i]);
				value += tmp;
			}
			length = 2 + varLen;
			break;

		case LLLVAR_HEX:
			if(inputLen < 2) {
				LOGF_TRACE("Field %d - Input too short to decode LLLVAR length", id);
				return false;
			}
			varLen = ((input[0]>>4) & 0x0f) * 1000;
			varLen += (input[0] & 0x0f) * 100;
			varLen += ((input[1]>>4) & 0x0f) * 10;
			varLen += (input[1] & 0x0f);
			input+=2;
			inputLen-=2;
			if(inputLen < varLen){
				tooShort = true;
				break;
			}
			if(length < varLen){
				tooLong = true;
				break;
			}

			for(int i=0; i<varLen; i++) {
				sprintf( tmp, "%02X", input[i]);
				value += tmp;
			}
			length = 2 + varLen;
			break;

		case LLVAR_AN:
		case LLVAR_ANS:
			varLen = ((input[0]>>4) & 0x0f) * 10;
			varLen += (input[0] & 0x0f);
			input++;
			inputLen--;
			if(inputLen < varLen){
				tooShort = true;
				break;
			}
			if(length < varLen){
				tooLong = true;
				break;
			}
			for(int i=0; i<varLen; i++) {
				value+= input[i];
			}
			length = 1 + varLen;
			break;

		case LLLVAR_AN:
		case LLLVAR_ANS:
			if(inputLen < 2){
				LOGF_TRACE("Field %d - Input too short to decode LLLVAR length", id);
				return false;
			}
			varLen = ((input[0]>>4) & 0x0f) * 1000;
			varLen += (input[0] & 0x0f) * 100;
			varLen += ((input[1]>>4) & 0x0f) * 10;
			varLen += (input[1] & 0x0f);
			input+=2;
			inputLen-=2;
			if(inputLen < varLen){
				tooShort = true;
				break;
			}
			if(length < varLen){
				tooLong = true;
				break;
			}
			for(int i=0; i<varLen; i++) {
				value+= input[i];
			}
			length = 2 + varLen;
			break;

		case FIXED_HEX:
			if(inputLen < length){
				tooShort = true;
				break;
			}
			for(int i=0; i<length; i++) {
				sprintf( tmp, "%02X", input[i]);
				value += tmp;
			}
			break;

		case FFIX_ATTBIN:
		default:
			LOGF_TRACE("Field %d - Unknown ISO8583 field encoding type [%d]", id, fieldDef->getEncoding());
			return false;
	}

	if( tooShort){
		LOGF_TRACE("Field %d - Input too short to decode", id);
		return false;
	}

	if( tooLong){
		LOGF_TRACE("Field %d - Variable length [%d] exceeds field max length definition [%d]", id, varLen, length);
		return false;
	}

	this->setFieldValue(id, value);
	if( fieldDef->getName().empty() )
	{

		LOGF_TRACE("Field %d - Decoded=[%s]", id, getFieldValue(id).c_str());
	}
	else
	{

		LOGF_TRACE("Field %d - %s - Decoded=[%s]", id, fieldDef->getName().c_str(), getFieldValue(id).c_str());
	}
	*len = length;
	return true;
}


/**
 *
 * @param id
 * @param value
 */
void ISO8583Message::setFieldValue(ISO8583Bits id, std::string value) {
	ISO8583FieldDef *fieldDef = this->getFieldDef(id);
	if(!fieldDef) return;

	setFieldInBitmap(id);

	if(fieldDef->getEncoding()==FIXED_BCD ||
		fieldDef->getEncoding()==FIXED_AN ||
		fieldDef->getEncoding()==FIXED_ANS) {
			int diff = value.size()-fieldDef->getLen();

			if(diff>0)
				this->fieldValues[id]=value.substr(0, value.size() - diff);
			else
				this->fieldValues[id]=value;

	}
	else {
		this->fieldValues[id]=value;
	}
}


/**
 *
 * @param id
 * @return
 */
std::string ISO8583Message::getFieldValue(ISO8583Bits id) {
	std::map<ISO8583Bits, std::string>::iterator it = this->fieldValues.find(id);
	if (it!= this->fieldValues.end()) return it->second;
	return "";
}

/**
 *
 * @param id
 * @param output
 * @param len
 */
bool ISO8583Message::encodeField(ISO8583Bits id, unsigned char *output, size_t *len) {
	size_t length;
	char tmp[4+1];
	char ch;
	char lenSize;

	ISO8583FieldDef *fieldDef = this->getFieldDef(id);
	if(!fieldDef)
		return false;

	std::string fieldValue = this->getFieldValue(id);

	if(fieldValue.empty()) {
		LOGF_TRACE("Field %d - Error encoding. Value is empty.", id );
		return false;
	}

	if( fieldDef->getName().empty() )
		LOGF_TRACE("Field %d - Encoding=[%s]", id, fieldValue.c_str());
	else
		LOGF_TRACE("Field %d - %s - Encoding=[%s]", id, fieldDef->getName().c_str(), fieldValue.c_str());

	length = fieldDef->getLen();

	switch(fieldDef->getEncoding()) {
		case FIXED_BCD:
			if(length%2) length++;
			while(fieldValue.size()<length) fieldValue.insert((size_t)0, length-fieldValue.length(), '0');
			this->convertASCII2BCD(fieldValue, output);
			*len = length/2;
			break;

		case FIXED_AN:
		case FIXED_ANS:
			while(fieldValue.size()<length) fieldValue += ' ';
			strncpy((char*)output, fieldValue.c_str(), length);
			*len = length;
			break;

		case FIXED_HEX:
			if(fieldValue.size()/2!=length) return false;
			*len = length;
			this->convertASCII2HEX(fieldValue, *len, output);
			break;

		case LLVAR_HEX:
		case LLLVAR_HEX:
			if(length<=99) {
				sprintf(tmp, "%02d", fieldValue.size()/2);
				ch =  (tmp[0] - 0x30) << 4;
				ch |= (tmp[1] - 0x30);
				*output = ch;
				output++;
				lenSize = 1;
			}
			else {
				sprintf(tmp, "%04d", fieldValue.size()/2);
				ch =  (tmp[0] - 0x30) << 4;
				ch |= (tmp[1] - 0x30);
				*output = ch;
				output++;
				ch =  (tmp[2] - 0x30) << 4;
				ch |= (tmp[3] - 0x30);
				*output = ch;
				output++;
				lenSize = 2;
			}

			this->convertASCII2HEX(fieldValue, fieldValue.size(), output);
			*len = lenSize + fieldValue.size()/2;
			break;


		case LLVAR_BCD:
		case LLVAR_TRACK:
			this->convertASCII2CBCD(fieldValue, output, &length);
			*len = length;
			break;

		case LLVAR_AN:
		case LLVAR_ANS:
		case LLLVAR_AN:
		case LLLVAR_ANS:

			if(length<=99) {
				sprintf(tmp, "%02d", fieldValue.size());
				ch =  (tmp[0] - 0x30) << 4;
				ch |= (tmp[1] - 0x30);
				*output = ch;
				output++;
				lenSize = 1;
			}
			else {
				sprintf(tmp, "%04d", fieldValue.size());
				ch =  (tmp[0] - 0x30) << 4;
				ch |= (tmp[1] - 0x30);
				*output = ch;
				output++;
				ch =  (tmp[2] - 0x30) << 4;
				ch |= (tmp[3] - 0x30);
				*output = ch;
				output++;
				lenSize = 2;
			}
			strncpy((char*)output, fieldValue.c_str(), fieldValue.size());
			*len = lenSize + fieldValue.size();
			break;

		default:
			LOGF_TRACE("Field %d - Encoding failed. Unknown encoding method=%d", id, fieldDef->getEncoding());
			return false;
	}

	return true;

}


/**
 *
 * @param value
 * @param len
 * @param output
 */
void ISO8583Message::convertASCII2BCD(std::string value, unsigned char *output) {
	unsigned char ch;

	for(int i=0; i<value.size(); i+=2) {
		//if(!isdigit(value[i])) return;
		ch = (value[i] - 0x30) << 4;
		ch |= value[i+1] - 0x30;
		*output = ch;
		output++;
	}
}


/**
 *
 * @param value
 * @param len
 * @param output
 */
void ISO8583Message::convertASCII2CBCD(std::string value, unsigned char *output, size_t *size) {
	char ch;
	unsigned char temp[2+1];

	sprintf((char*)temp, "%2d", value.size());
	ch =  (temp[0] - 0x30) << 4;
	ch |= (temp[1] - 0x30);

	memcpy(output++, &ch, 1);

	if(value.size()%2!=0) value+= '0';

	for(int i=0; i<value.size(); i+=2) {
		//if(!isdigit(value[i])) return;
		ch = (value[i] - 0x30) << 4;
		ch |= value[i+1] - 0x30;
		*output = ch;
		output++;
	}

	*size = 1+value.size()/2;
}


/**
 *
 * @param value
 * @param len
 * @param output
 */
void ISO8583Message::convertASCII2HEX(std::string value, size_t len, unsigned char *output) {
	int i,j;
	char ch;

	for(i=0,j=0;j<len*2;j++) {
		ch=value[j];
		if(ch<0x30 || ch>0x39) {
			switch(value[j]) {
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
		if(!(j%2))
			output[i] = ((ch<<4) & 0xf0);
		else {
			output[i] |= (ch & 0x0f);
			i++;
		}

	}
}

void ISO8583Message::enableReversal(){
	this->buildReversal = true;
}
void ISO8583Message::disableReversal(){
	this->buildReversal = false;
}
