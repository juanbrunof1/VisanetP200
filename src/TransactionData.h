#ifndef SRC_TRANSACTIONDATA_H_INCLUDED
#define SRC_TRANSACTIONDATA_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <Database/Database.h>
#include "Comm/ECR.h"
#include "Comm/CommVN.h"
#include <vector>
#include <bitset>

class TransactionData {
	public:
		TransactionData();
		~TransactionData();

		typedef enum 	{	TRX_TYPE_UNDEF	= 0				,
							TRX_TYPE_SALE					,
							TRX_TYPE_SALE_OFFLINE			,
							TRX_TYPE_VOID_SALE				,
							TRX_TYPE_LOAD_MAC_WORKING_KEY	,
							TRX_TYPE_LOAD_PIN_WORKING_KEY	,
							TRX_TYPE_SETTLEMENT				,
							TRX_TYPE_AUTH					,
							TRX_TYPE_COMPLETION				,
							TRX_TYPE_SALE_CTLS				,
							TRX_TYPE_LOAD_AUTH_KEY			,
							TRX_TYPE_REFUND					,
							TRX_TYPE_ECR
													} TRX_TYPE;

		typedef enum 	{	ENTRY_MODE_UNDEF		=0x000000,
							ENTRY_MODE_MSR			=0x000001,
							ENTRY_MODE_CHIP			=0x000002,
							ENTRY_MODE_MANUAL		=0x000003,
							ENTRY_MODE_FORCE_MSR	=0x000004,
							ENTRY_MODE_FORCE_CHIP	=0x000005,
							ENTRY_MODE_CTLS			=0x000006,
							ENTRY_MODE_CTLS_MSR		=0x000007 }  ENTRY_MODE;

		typedef enum 	{	TRX_STATUS_UNDEF,
							TRX_STATUS_APPROVED_OFFLINE,
							TRX_STATUS_GO_ONLINE } EMV_TRX_STATUS;

		typedef enum	{	ACC_TYPE_SAVINGS	=1,
							ACC_TYPE_CHECKING	=2,
							ACC_TYPE_CREDIT		=3	} ACC_TYPE;

		typedef enum	{	CARD_TYPE_UNDEF		= 0,
							CARD_TYPE_CREDIT	   ,
							CARD_TYPE_DEBIT			} CARD_TYPE;

		unsigned int recID_Transactions;
		unsigned int recID_Currencies;
		unsigned int recID_CardRanges;
		unsigned int recID_Issuers;
		unsigned int recID_IssuersGroups;
		unsigned int recID_Acquirers;
		unsigned int recID_Comms;
		unsigned int recID_ISO8583;
		unsigned int recID_BatchDescriptors;

		unsigned int recID_Void;					// related void transaction
		char card_pan[20+1];
		char card_name[27+1];
		char card_exp_date[4+1];
		char card_svc[3+1];
		char card_disc_data[72];
		char card_track2[41+1];
		char AID[14];
		char AppLabel[16];

		std::string baseAmount;
		std::string CVV2;

		std::string traceNumber;
		std::string terminalID;
		std::string merchantNumber;
		std::string transactionId;


		ENTRY_MODE entryMode;
		bool fallBackEnabled;
		EMV_TRX_STATUS emvTrxStatus;
		TRX_TYPE trxType;
		CommandType commandType;
		CommandType lastCommandType;

		std::string trxTime;
		std::string trxDate;
		std::string trxUUID;

		CARD_TYPE cardType;
		ACC_TYPE accountType;

		unsigned int sentToHost;
		bool isAmex;
		bool isECR;
		bool restart;

		std::string calculatePosEntryMode();

		void setTextVar(std::string key, std::string value);
		std::string getTextVar(std::string key);

		void setIntVar(std::string key, int value);
		int getIntVar(std::string key);

		void removeTextVar(const std::string& key);
		void removeIntVar(const std::string& key);

		unsigned int purchaseItemSize();
		void setPurchaseItem(std::string value);
		std::string getPurchaseItem(unsigned int index);
		void resetPurchaseItem();
		void removeLastPurchaseItem();
		void resetAll();

		int connresult;

		CommVN* ecrComms;
		unsigned char serialBuffer[512];
		bool isPreConnect;
		std::bitset<8> configOptions;
		std::map<std::string, std::string> configExtra;
		std::vector<unsigned int> tlvFields;
		bool isCommandProcessed;
		bool goToHomeDSP;

		TransactionData* relatedTrx;		// used for COMPLETION and VOID related transactions
		unsigned int itemCount;
		unsigned int itemMax;

		typedef struct{
			bool isExpired;
			long startTime;
			long elapsedMilliSeconds;
			long remainingMilliSeconds;
			long fullMilliSeconds;

			void reset(){
				isExpired = false;
				elapsedMilliSeconds = 0;
				fullMilliSeconds = 30000;
				remainingMilliSeconds = fullMilliSeconds;
			}
		}Timer;
		Timer timer;

		int idleScreenID;

	private:
		std::map<std::string, std::string> textVars;
		std::map<std::string, int> intVars;
		std::vector<std::string> purchaseItems;

		bool itemsHaveDescription(std::string description);
};

#endif
