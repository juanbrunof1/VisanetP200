#ifndef CORE_ISO8583_ISO8583DEFS_H_INCLUDED
#define CORE_ISO8583_ISO8583DEFS_H_INCLUDED

namespace core {

#define ISO8583_PACKET_MAX_LEN

typedef enum  {
	BIT_NONE,
	B1_BITMAP, 			// Bit 1  - Not Used
	B2_PAN,       		// Bit 2  - Primary Account Number
	B3_PROC,      		// Bit 3  - Processing Code
	B4_TOTAM,     		// Bit 4  - Amount, Transaction
	B5_EMPTY,     		// Bit 5  - Not Used
	B6_EMPTY,     		// Bit 6  - Not Used
	B7_TIMESTAMP,    	// Bit 7  - Not Used
	B8_EMPTY,     		// Bit 8  - Not Used
	B9_EMPTY,     		// Bit 9  - Not Used
	B10_EMPTY,    		// Bit 10 - Not Used
	B11_STAN,     		// Bit 11 - Systems Trace Audit Number
	B12_TIME,     		// Bit 12 - Time, Transaction
	B13_DATE,     		// Bit 13 - Date, Transaction
	B14_EXPD,     		// Bit 14 - Date, Expiry
	B15_EMPTY,    		// Bit 15 - Not Used
	B16_EMPTY,    		// Bit 16 - Not Used
	B17_EMPTY,    		// Bit 17 - Not Used
	B18_EMPTY,    		// Bit 18 - Not Used
	B19_EMPTY,    		// Bit 19 - Not Used
	B20_EMPTY,    		// Bit 20 - Not Used
	B21_EMPTY,    		// Bit 21 - Not Used
	B22_POSE,     		// Bit 22 - POS Entry Mode
	B23_EMPTY,    		// Bit 23 - Not Used
	B24_NII,      		// Bit 24 - Network International Identifier
	B25_POCC,     		// Bit 25 - POS Condition Code
	B26_EMPTY,    		// Bit 26 - Not used
	B27_EMPTY,    		// Bit 27 - Not Used
	B28_EMPTY,    		// Bit 28 - Not Used
	B29_EMPTY,    		// Bit 29 - Not Used
	B30_EMPTY,    		// Bit 30 - Not Used
	B31_EMPTY,    		// Bit 31 - Not Used
	B32_EMPTY,    		// Bit 32 - Not Used
	B33_EMPTY,    		// Bit 33 - Not Used
	B34_EMPTY,    		// Bit 34 - Not Used
	B35_TRK2,     		// Bit 35 - Track 2 Data
	B36_EMPTY,    		// Bit 36 - Not Used
	B37_RRN,      		// Bit 37 - Retrieval Reference Number
	B38_AUTH,     		// Bit 38 - Auth Id Response code
	B39_RESP_CODE,		// Bit 39 - Not Used
	B40_EMPTY,    		// Bit 40 - Not Used
	B41_TID,      		// Bit 41 - Terminal Id
	B42_ACCID,    		// Bit 42 - Acquire Id
	B43_ACCNAME,  		// Bit 43 - Acquire Name
	B44_RSPA,     		// Bit 44 - Additional Response Data
	B45_TRK1,     		// Bit 45 - AMEX Trk1
	B46_EMPTY,    		// Bit 46 - Not Used
	B47_EMPTY,    		// Bit 47 - Not Used
	B48_PRIVA,    		// Bit 48 - Additional Private Data
	B49_CURR,    		// Bit 49 - Currency code
	B50_EMPTY,    		// Bit 50 - Not Used
	B51_EMPTY,    		// Bit 51 - Not Used
	B52_PIN,      		// Bit 52 - PIN number
	B53_SCI,      		// Bit 53 - Security Control Info
	B54_ADDAMT,   		// Bit 54 - Additional amounts, usually tip
	B55_ICC,      		// Bit 55 - ICC System Related Data
	B56_EMPTY,    		// Bit 56 - Not Used
	B57_EMPTY,    		// Bit 57 - Not Used
	B58_EMPTY,    		// Bit 58 - Not Used
	B59_EMPTY,    		// Bit 59 - Not Used
	B60_PRIVATE,  		// Bit 60 - Private Field 60
	B61_PRIVATE,  		// Bit 61 - Private Field 61
	B62_PRIVATE,  		// Bit 62 - Private Field 62
	B63_PRIVATE,  		// Bit 63 - Private Field 63
	B64_MAC,    		// Bit 64 - Not Used
	B65_EMPTY,    		// Bit 65 - Not Used
	B66_EMPTY,    		// Bit 66 - Not Used
	B67_EMPTY,    		// Bit 67 - Not Used
	B68_EMPTY,    		// Bit 68 - Not Used
	B69_EMPTY,    		// Bit 69 - Not Used
	B70_EMPTY,    		// Bit 70 - Not Used
	B71_EMPTY,    		// Bit 71 - Not Used
	B72_EMPTY,    		// Bit 72 - Not Used
	B73_EMPTY,    		// Bit 73 - Not Used
	B74_EMPTY,    		// Bit 74 - Not Used
	B75_EMPTY,    		// Bit 75 - Not Used
	B76_EMPTY,    		// Bit 76 - Not Used
	B77_EMPTY,    		// Bit 77 - Not Used
	B78_EMPTY,    		// Bit 78 - Not Used
	B79_EMPTY,    		// Bit 79 - Not Used
	B80_EMPTY,    		// Bit 80 - Not Used
	B81_EMPTY,    		// Bit 81 - Not Used
	B82_EMPTY,    		// Bit 82 - Not Used
	B83_EMPTY,    		// Bit 83 - Not Used
	B84_EMPTY,    		// Bit 84 - Not Used
	B85_EMPTY,    		// Bit 85 - Not Used
	B86_EMPTY,    		// Bit 86 - Not Used
	B87_EMPTY,    		// Bit 87 - Not Used
	B88_EMPTY,    		// Bit 88 - Not Used
	B89_EMPTY,    		// Bit 89 - Not Used
	B90_EMPTY,    		// Bit 90 - Not Used
	B91_EMPTY,    		// Bit 91 - Not Used
	B92_EMPTY,    		// Bit 92 - Not Used
	B93_EMPTY,    		// Bit 93 - Not Used
	B94_EMPTY,    		// Bit 94 - Not Used
	B95_EMPTY,    		// Bit 95 - Not Used
	B96_EMPTY,    		// Bit 96 - Not Used
	B97_EMPTY,    		// Bit 97 - Not Used
	B98_EMPTY,    		// Bit 98 - Not Used
	B99_EMPTY,    		// Bit 99 - Not Used
	B100_EMPTY,    		// Bit 100 - Not Used
	B101_EMPTY,    		// Bit 101 - Not Used
	B102_EMPTY,    		// Bit 102 - Not Used
	B103_EMPTY,    		// Bit 103 - Not Used
	B104_EMPTY,    		// Bit 104 - Not Used
	B105_EMPTY,    		// Bit 105 - Not Used
	B106_EMPTY,    		// Bit 106 - Not Used
	B107_EMPTY,    		// Bit 107 - Not Used
	B108_EMPTY,    		// Bit 108 - Not Used
	B109_EMPTY,    		// Bit 109 - Not Used
	B110_EMPTY,    		// Bit 110 - Not Used
	B111_EMPTY,    		// Bit 111 - Not Used
	B112_EMPTY,    		// Bit 112 - Not Used
	B113_EMPTY,    		// Bit 113 - Not Used
	B114_EMPTY,    		// Bit 114 - Not Used
	B115_EMPTY,    		// Bit 115 - Not Used
	B116_EMPTY,    		// Bit 116 - Not Used
	B117_EMPTY,    		// Bit 117 - Not Used
	B118_EMPTY,    		// Bit 118 - Not Used
	B119_EMPTY,    		// Bit 119 - Not Used
	B120_EMPTY,    		// Bit 120 - Not Used
	B121_EMPTY,    		// Bit 121 - Not Used
	B122_EMPTY,    		// Bit 122 - Not Used
	B123_EMPTY,    		// Bit 123 - Not Used
	B124_EMPTY,    		// Bit 124 - Not Used
	B125_EMPTY,    		// Bit 125 - Not Used
	B126_EMPTY,    		// Bit 126 - Not Used
	B127_EMPTY,    		// Bit 127 - Not Used
	B128_EMPTY,    		// Bit 128 - Not Used
	TPDU,
	MSGTYPE,
	BITMAP
} ISO8583Bits;

typedef enum  {
	FFORMAT_NONE,
	FIXED_BCD,				// Fixed Numeric
	FIXED_AN,				// Fixed Alpha Numeric
	FIXED_ANS,				// Fixed Alpha Numeric Special
	FIXED_HEX,
	FFIX_ATTBIN,  			// Fixed Binary
	LLVAR_BCD, 				// LL Variable Numeric
	LLVAR_HEX,
	LLLVAR_HEX,
	LLVAR_TRACK, 			// LL Variable Track data
	LLVAR_AN,			// LL Variable Alpha Numeric not supported
	LLVAR_ANS,			// LL Variable Alpha Numeric Special
	FLLLVAR_ATTN, 			// LLL Fixed Numeric
	LLLVAR_AN,			// LLL Variable Alpha Numeric
	LLLVAR_ANS,   		// LLL Variable Alpha Numeric Special
} ISO8583FieldEncoding;


//
//	Bitmap Byte 1
//
#define B11_SBTMAP  0x80		// Bit 1  - Secondary Bit Map
#define B12_PAN     0x40		// Bit 2  - Primary Account Number
#define B13_PROC	0x20		// Bit 3  - Processing Code
#define B14_TOTAM   0x10		// Bit 4  - Amount, Transaction
#define B15_EMPT   	0x08		// Bit 5  - Not Used
#define B16_EMPT   	0x04		// Bit 6  - Not Used
#define B17_TIMESTAMP	0x02	// Bit 7  - Transmission datetime
#define B18_EMPT	0x01		// Bit 8  - Not Used
//
//	Bitmap Byte 2
//
#define B21_EMPT   	0x80		// Bit 9  - Not Used
#define B22_EMPT   	0x40		// Bit 10 - Not Used
#define B23_STAN    0x20		// Bit 11 - Systems Trace Audit Number
#define B24_TIME    0x10		// Bit 12 - Time, Local Trans.
#define B25_DATE    0x08		// Bit 13 - Date, Local Trans.
#define B26_EXPD	0x04		// Bit 14 - Date, Expiration
#define B27_EMPT	0x02		// Bit 15 - Not Used
#define B28_EMPT   	0x01		// Bit 16 - Not Used
//
//	Bitmap Byte 3
//
#define B31_EMPT	0x80		// Bit 17 - Not Used
#define B32_MERTYP	0x40		// Bit 18 - merchant type
#define B33_EMPT	0x20		// Bit 19 - Not Used
#define B34_EMPT	0x10		// Bit 20 - Not Used
#define B35_EMPT	0x08		// Bit 21 - Not Used
#define B36_POSE	0x04		// Bit 22 - POS Entry Mode
#define B37_EMPT	0x02		// Bit 23 - Not Used
#define B38_NII		0x01		// Bit 24 - Network International Identifier
//
//	Bitmap Byte 4
//
#define B41_POCC	0x80		// Bit 25 - POS Condition Code
#define B42_EMPT	0x40		// Bit 26 - Not Used
#define B43_EMPT   	0x20		// Bit 27 - Not Used
#define B44_EMPT	0x10		// Bit 28 - Not Used
#define B45_EMPT	0x08		// Bit 29 - Not Used
#define B46_EMPT	0x04		// Bit 30 - Not Used
#define B47_EMPT	0x02		// Bit 31 - Not Used
#define B48_AIIC	0x01		// Bit 32 - AIIC
//
//	Bitmap Byte 5
//
#define B51_EMPT	0x80		// Bit 33 - Not Used
#define B52_EMPT	0x40		// Bit 34 - Not Used
#define B53_TRK2    0x20		// Bit 35 - Track 2 Data
#define B54_EMPT	0x10		// Bit 36 - Not Used
#define B55_RRN 	0x08		// Bit 37 - Retrieval Reference Number
#define B56_AUTH	0x04		// Bit 38 - Auth. Id. Response
#define B57_RSP		0x02		// Bit 39 - Response Code
#define B58_EMPT	0x01		// Bit 40 - Not Used
//
//	Bitmap Byte 6
//
#define B61_TID		0x80		// Bit 41 - Terminal Id
#define B62_ACCID	0x40		// Bit 42 - Acquire Id
#define B63_ACCNAM  0x20		// Bit 43 - Acquire Name
#define B64_EMPT	0x10		// Bit 44 - Not Used
#define B65_TRK1	0x08		// Bit 45 - Track 1 Data
#define B66_EMPT	0x04		// Bit 46 - Not Used
#define B67_EMPT	0x02		// Bit 47 - Not Used
#define B68_ADDPRV  0x01		// Bit 48 - Add. Data - Private
//
//	Bitmap Byte 7
//
#define B71_CODE	0x80		// Bit 49 - Currency code, transaction
#define B72_EMPT	0x40		// Bit 50 - Not Used
#define B73_EMPT   	0x20		// Bit 51 - Not Used
#define B74_PIN 	0x10		// Bit 52 - PIN Data
#define B75_SCI 	0x08		// Bit 53 - Security Control Info
#define B76_ADDAMT 	0x04		// Bit 54 - Additional Amounts
#define B77_ICC 	0x02		// Bit 55 - ICC Related data
#define B78_EMPT	0x01		// Bit 56 - Not Used
//
//	Bitmap Byte 8
//
#define B81_EMPT	0x80		// Bit 57 - Not Used
#define B82_EMPT	0x40		// Bit 58 - Not Used
#define B83_EMPT   	0x20		// Bit 59 - Not Used
#define B84_BIT60 	0x10		// Bit 60 - Private Field 60
#define B85_BIT61 	0x08		// Bit 61 - Private Field 61 Product Codes
#define B86_BIT62   0x04		// Bit 62 - Private Field 62 Invoice/ECR Reference. #
#define B87_BIT63 	0x02		// Bit 63 - Private Field 63 Additional Data
#define B88_BIT64	0x01		// Bit 64 - Private Field 64 Message Authentication Code

}

#endif
