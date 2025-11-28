#ifndef ECR_H_
#define ECR_H_

#include <string>

typedef enum {
	 ECR_BUF_LEN			=0x000250, // length in bytes
	 ECR_READ_TIMEOUT		=0x000020, // rs232 timeout in seconds
	 ECR_SUCCESS			=0x000000,
	 ECR_CONTINUE			=0x000001,
	 ECR_BAD_PKT			=0x000002,
	 ECR_BAD_LRC			=0x000003,
	 ECR_BAD_FMT			=0x000004,
	 ECR_TRAN_COD_ERR		=0x000005,
	 ECR_NAK_RCVD			=0x000006,
	 ECR_WRNG_PKT			=0x000007,
	 ECR_ERROR				=0x000008,
	 ECR_CMD_UNKNOWN		=0x000009,
	} ECRCode;

#define SOH		0x01   /**< Start of header. */
#define STX		0x02   /**< Start of text. */
#define ETX		0x03   /**< End of text. */
#define EOT		0x04   /**< End of transmission. */
#define ENQ		0x05  /**< Enquiry. */
#define ACK		0x06   /**< Acknowledge. */
//#define ACK1	0x07    /**< Acknowledge 1. */
#define DLE		0x10  /**< Data link escape. */
#define NAK		0x15   /**< Negative acknowledge. */
#define SYN		0x16   /**< Synchronous idle. */
#define ETB		0x17   /**< End of transmission block. */
#define IFS		0x1C   /**< Inter field separator. */
#define US		0x1F  /**< Unit separator. */
#define STXp	0x82  /**< STX with even parity. */
#define NAKp	0x95  /**< NAK with even parity. */
#define EOTp	0x84  /**< EOT with even parity. */

// VALORES
const unsigned short OK = 0x00;
const unsigned short coilOn = 0xFF00;
const unsigned short coilOff = 0x0000;

// LIMITES
const unsigned long operationsNumber = 2;
const unsigned long registersTypesNumber = 4;
const unsigned long indexModbusDeviceError = 129;
const unsigned long maxECRErrors = 3;
const unsigned long maxCharacterIntervals = 11;
const unsigned long maxRegisterBlock = 65536;
const unsigned long commandCodeOffset = 128;

// OTROS ERRORES
const unsigned long errFrame = 156;
const unsigned long errAmount = 157;
const unsigned long errAddressOutOfBounds = 158;

const unsigned long characterIntervals[11] =
{
		500, 184, 92, 46, 23, 12, 6, 3, 2, 1, 1
};

	typedef enum {
		CMD_NO_COMMAND		  			=0x000000,
		CMD_CONFIG       	  			=0x000002,  // CF0 : Set Parameters Configuration To Reference Application Running In Terminal Device
		CMD_CARD_REQUEST	  			=0x000003,  // IEA : Optional Promp Message After Insert or Slide Card
		CMD_ONLINE_TRANSACTION_STATUS	=0x000004,  // IE1 : Get Status Data (Only For ENV Online Transactions) From Host
		CMD_CARD_REMOVE					=0x000005,	// RMV : Request Remove Card
		CMD_PURCHASE_ITEM				=0x000006,	// ITE : Add/Remove Purchase Item
		CMD_INJECT_MASTER_KEY			=0x000007,	// C02 : Inject Master Key
		CMD_SIGNATURE					=0x000008,	// FIR : Request Manual Signature
		CMD_EDIT_CONFIG					=0x000009,	// CFG : Edit Parameters Configuration
		CMD_DSP							=0x00000A,	// CFG : Edit Parameters Configuration
		CMD_RDR							=0x00000B,	// RDR : MSR raw reading
		CMD_EDIT_BINES					=0x00000C,	// CFG : Edit Parameters Configuration
	} CommandType;

#endif /*ECR_H_*/
