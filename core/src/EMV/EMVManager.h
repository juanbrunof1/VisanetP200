#ifndef CORE_EMVMANAGER_H_INCLUDED
#define CORE_EMVMANAGER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <emv/emv_ct_interface.h>
#include <map>
#include <string>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../Security/SecurityManager.h"

namespace core {

typedef int (*EmvAppSelection_CB)(std::vector <std::string>* labels);

class EMVManager {
	public:
		typedef enum  {SUCCESS=0, FAILURE, TIMEOUT, FALLBACK, CANCEL, BLOCKED, APPROVED_OFFLINE, GO_ONLINE, DECLINED, PINBYPASS, APP_BLOCKED }  EMV_RESULT;
		EMVManager();
		~EMVManager();
		EMV_RESULT init(SecurityManager* secMgr);
		EMV_RESULT waitForCardInsertion(unsigned long tout);
		EMV_RESULT waitForCardRemoval(unsigned long tout);
		bool isCardInserted();

		EMV_RESULT setupInitialConfig();
		EMV_RESULT startTransaction(unsigned char trxType, std::string trxDate, std::string trxTime, std::string trxSeqNbr);
		EMV_RESULT selectApplication();
		EMV_RESULT readApplicationData();

		EMV_RESULT continueOffline(std::string trxAmount,  std::string trxCashback, std::string curCode, size_t curExponent);
		EMV_RESULT continueOnLine (	std::string hostRespCode, std::string hostAuthCode,
									std::string tag91, std::string script71, std::string script72);

		EMV_RESULT stopTransaction();

		void setAppSelection_CB(EmvAppSelection_CB cb);

		void setPinParams (	bool allowBypass, std::string htmlTemplate, unsigned long tout, unsigned char minLen, unsigned char maxLen,
							std::string msg1, std::string msg2, std::string wrongPinMsg, std::string wrongPingLastRetryMsg, std::string PAN);


		std::string getPAN();
		std::string getExpDate();
		std::string getTrack2();

		std::string getTag(unsigned long tagID, bool onlyValue);

		std::string getEncryptedPinBlock();

	private:
		bool sessionStarted;
		std::string PAN;
		std::string expDate;
		std::string track2;
		unsigned char TVR[5];
		std::map<unsigned long, std::string> tags;

	    //Taken from ADK 4.2.2. Deprecated in 4.3.x
	    typedef struct EMV_CT_ENTER_PIN_STRUCT // EMV_CT_ENTER_PIN_TYPE
	    {
	      const char    *pcHtml;                   ///< HTML display layout description @n If prefixed with '@' it's interpreted as filename, search path from EMV_CT_SetResourceDir() is used @n elsewhere: string with HTML descriptions
	      unsigned char  ucPinAlgo;                ///< For offline PIN use @c EMV_PIN, for domestic or online PIN: @c POST_PROC_PIN (see vault/pinentry.h)
	      unsigned char  ucAutoEnter;              ///< Bool flag if confirmation is automatically done after all needed digits are entered (=> customer does not need to press "Enter" button).
	      unsigned char  ucClearAll;               ///< Bool flag if clear key should clear all enter digits at once. If @c false is given: clear key will only erase the last entered digit.
	      unsigned long  ulEchoChar;               ///< Character to be displayed for each entered digit (e.g. "*")
	      unsigned long  ulBypassKey;              ///< If PIN bypass is allowed the key code for bypass shall be given here. The key code values may dependent on the platform used, see GUIADK interface for values
	      long           lTimeoutMs;               ///< Timeout in milliseconds
	      unsigned char  ucEnableCallback;         ///< Bool flag if callback @ref TAG_BF0A_CBK_ENTER_PIN shall be invoked regularly during PIN entry, used e.g. to realize an abort via ECR interface
	      unsigned char  ucMinlen;                 ///< Minimum length of input, not configurable for Velocity kernel
	      unsigned char  ucMaxlen;                 ///< Maximum length of intput, not configurable for Velocity kernel
	      unsigned char  ucDefFillChar;            ///< Default fill character, not configurable for Velocity kernel
	      unsigned char  ucPosX;                   ///< x position for entry, not configurable for Velocity kernel
	      unsigned char  ucPosY;                   ///< y position for entry, not configurable for Velocity kernel
	      unsigned long  ulOverallTimeoutMs;       ///< Overall timeout, not configurable for Velocity kernel
	      unsigned long  ulFirstkeyTimeoutMs;      ///< Timeout for first key entry, not configurable for Velocity kernel
	      unsigned char  ucInputType;              ///< secured/non-secured PIN entry, not configurable for Velocity kernel, value follows the Verix kernel specification and is proprietary to that.
	      unsigned char  ucAbortOnPINEntryTimeOut; ///< Abort on PIN entry timeout, not configurable for Velocity kernel
	      char          *pcAmount;                 ///< forwarded as value["amount"] to GUI, only for Velocity kernel
	      char          *pcExtra;                  ///< forwarded as value["extra"] to GUI, only for Velocity kernel
	      char          *pcExtra2;                 ///< forwarded as value["extra2"] to GUI, only for Velocity kernel
	      char          *pcMsgPIN;                 ///< forwarded as value["msgPIN"] to GUI, only for Velocity kernel
	      char          *pcMsgAmount;              ///< forwarded as value["msgAmount"] to GUI, only for Velocity kernel
	      char          *pcMinPinLen;              ///< forwarded as value["minPinLen"] to GUI, only for Velocity kernel
	      char          *pcMaxPinLen;              ///< forwarded as value["maxPinLen"] to GUI, only for Velocity kernel
	      char          *pcCurrentRegionPath;      ///< current region path as returned by uiCurrentRegionPath(), only for Velocity kernel
	      unsigned char  InfoIncludedData[8];      ///< Information which of these data was provided, see @ref DEF_ENTER_PIN_DATA
	    } EMV_CT_ENTER_PIN_TYPE;

	    EMV_CT_SELECT_TYPE emvStartData;
	    EMV_CT_ENTER_PIN_TYPE* pinParams;


	    void setContinueOptions();
		bool parseTrack2(unsigned char *buffer, size_t len);

		static void emvCallback(unsigned char *pucSend, unsigned short sSendSize, unsigned char *pucReceive, unsigned short *psReceiveSize, void* externalData);

		EmvAppSelection_CB emvAppSelection_CB;
		EMV_RESULT obtainResult(EMV_ADK_INFO result);
		EMV_RESULT enterOfflinePIN();
		EMV_RESULT enterOnlinePIN();

		SecurityManager* secMgrReference;			// required for online pin calculation
		std::string pinParamHtmlTemplate;
		std::string pinParamHtmlTemplateFormatted;
		std::string pinParamMsg1;
		std::string pinParamMsg2;
		std::string pinParamMinLen;
		std::string pinParamMaxLen;
		std::string pinParamWrongPinMsg;
		std::string pinParamWrongPinLastRetryMsg;
		std::string pinParamPAN;
		std::string encryptedPinBlock;

};

}

#endif
