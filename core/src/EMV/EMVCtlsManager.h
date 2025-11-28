#ifndef CORE_EMVCTLSMANAGER_H_INCLUDED
#define CORE_EMVCTLSMANAGER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <emv/emv_ctls_interface.h>
#include <map>
#include <string>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../Security/SecurityManager.h"

namespace core {

typedef int (*EmvAppSelection_CB)(std::vector <std::string>* labels);
typedef int (*DisplayText_CB)(int error, void* thisObject);

class EMVCtlsManager {
	public:


		typedef enum  {SUCCESS=0, FAILURE, TIMEOUT, FALLBACK, CANCEL, BLOCKED, APPROVED_OFFLINE, GO_ONLINE, DECLINED, PINBYPASS }  EMV_RESULT;
		
		typedef enum  {CTLS_UNDEF=0,CTLS_CHIP, CTLS_MSR}  EMV_CTLS_TYPE;
		EMVCtlsManager();
		~EMVCtlsManager();
		void initializeLeds();
		EMV_RESULT init(SecurityManager* secMgr, std::string curLayout, std::string LEDsLayout);

		EMV_RESULT startTransaction (	unsigned char trxType, std::string trxDate, std::string trxTime, std::string trxSeqNbr,
										std::string trxAmount, std::string trxCashback, std::string curCode, unsigned char curExponent);

		EMV_RESULT continueOffline();
		EMV_RESULT continueOnline(std::string hostRespCode);
		EMV_RESULT stopTransaction();

//		EMV_RESULT setAppConfigDEPRECATED(EMV_CTLS_APPLI_TYPE* pxAID, EMV_CTLS_APPLIDATA_TYPE* pxAppliData);
		EMV_RESULT setAppConfig(EMV_CTLS_APPLI_TYPE* pxAID, EMV_CTLS_APPLIDATA_SCHEME_SPECIFIC_TYPE* pxAppliData);

		bool isOnlinePINRequired();
		bool isSignatureRequired();

		bool getPassPay();
		std::string getPAN();
		std::string getExpDate();
		std::string getTrack2();
		std::string getTag(unsigned long tagID, bool onlyValue);

		void addCTLSApp(EMV_CTLS_APPLI_KERNEL_TYPE* aid);

		EMV_CTLS_TYPE getCtlsType ();
		int getCtlsResult();

		void setDisplayText_CB(DisplayText_CB cb, void* thisObject);

	private:
		std::string curLayout;
		std::string LEDsLayout;
		bool requiresOnlinePIN;
		bool requiresSignature;

		bool passPay;

		bool sessionStarted;
		std::string PAN;
		std::string expDate;
		std::string track2;

		std::map<unsigned long, std::string> tags;

		std::vector <EMV_CTLS_APPLI_KERNEL_TYPE*> registeredApps;

		unsigned char TVR[5];
		EMV_CTLS_START_TYPE emvStartData;
		EMV_CTLS_TYPE emvCtlsType;
		bool parseTrack2(unsigned char *buffer, size_t len);
		struct DE_SETTINGS
		{
		    DE_SETTINGS()
		    {
		        dataExchangeFlowFlag = 0;
		        memset(&TagsToRead_DF8112, 0, sizeof TagsToRead_DF8112);
		        memset(&TagsToWriteBeforeGenAC_FF8102, 0, sizeof TagsToWriteBeforeGenAC_FF8102);
		        memset(&TagsToWriteAfterGenAC_FF8103, 0, sizeof TagsToWriteAfterGenAC_FF8103);
		        ProceedToFirstWriteFlag_DF8110 = 254;
		        memset(DSRequestedOperatorID_9F5C, 0xFF, sizeof DSRequestedOperatorID_9F5C);
		        memset(&additionalTags, 0, sizeof additionalTags);
		    }

		    bool               dataExchangeFlowFlag;
		    EMV_CTLS_DATA_TYPE TagsToRead_DF8112;
		    EMV_CTLS_DATA_TYPE TagsToWriteBeforeGenAC_FF8102;
		    EMV_CTLS_DATA_TYPE TagsToWriteAfterGenAC_FF8103;
		    unsigned char      ProceedToFirstWriteFlag_DF8110;
		    unsigned char      DSRequestedOperatorID_9F5C[8];
		    EMV_CTLS_DATA_TYPE additionalTags;
		};

		DisplayText_CB displayText_CB;
		void* displayText_CB_obj;
		int resultCtls;

		EMV_RESULT setupInitialConfig(	unsigned char trxType, std::string trxDate, std::string trxTime, std::string trxSeqNbr,
										std::string trxAmount, std::string trxCashback, std::string curCode, unsigned char curExponent);

		static void emvCallback(unsigned char *pucSend, unsigned short sSendSize, unsigned char *pucReceive, unsigned short *psReceiveSize, void* externalData);
};

}

#endif
