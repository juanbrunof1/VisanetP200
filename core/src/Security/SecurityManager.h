#ifndef CORE_SECURITY_SECURITYMANAGER_H_INCLUDED
#define CORE_SECURITY_SECURITYMANAGER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------


namespace core {

class SecurityManager {
	public:
		typedef enum  {SUCCESS=0, FAILURE=1, CANCEL, TIMEOUT, PINBYPASS}  SECURITY_RESULT;


		typedef enum  {
			PIN_ENTRY_MANDATORY 	= 0,		/**< Mandatory entry */
			PIN_ENTRY_OPTIONAL 		= 1,		/**< PIN optional */
			PIN_ENTRY_OPTIONAL2		= 2,		/**< PIN optional/0-lenght PIN Encryption */
			PIN_ENTRY_OPTIONAL3		= 3			/**< 0-length PIN */

		} PIN_ENTRY_TYPE;

		SecurityManager();
		SECURITY_RESULT initialize();
		SECURITY_RESULT resetKeys();
		SECURITY_RESULT loadMasterKey(unsigned char scriptIdx, unsigned char keyIdx, unsigned char* masterKey, size_t keyLen);
		SECURITY_RESULT selectHost(unsigned char hostID);
		SECURITY_RESULT selectKey(unsigned char keyID);
		SECURITY_RESULT updateMACEncKey(char *key);
		SECURITY_RESULT updatePINEncKey(char *key);
		SECURITY_RESULT updateDataEncKey(char *key);
		SECURITY_RESULT calculateMAC(unsigned char* input, size_t len, unsigned char* output);
		SECURITY_RESULT checkMasterKey(unsigned char scriptIdx, unsigned char keyIdx);
		//SECURITY_RESULT checkMasterKey(unsigned char keyIdx); // PGC Migracion ADK 4.7.5
		SECURITY_RESULT checkMACKey(unsigned char scriptIdx, unsigned char keyIdx);
		SECURITY_RESULT enterAndEncryptPIN(std::string htmlFile, std::string textLine1, std::string textLine2, std::string PAN, PIN_ENTRY_TYPE entryType, unsigned char minLen, unsigned char maxLen, std::string &encryptedPinBlock);
		SECURITY_RESULT encryptData(unsigned char* plainData, size_t plainDataLen, unsigned char* encryptedData, size_t* encryptedDataLen);
		SECURITY_RESULT encryptData(std::string plainString, std::string& encryptedString);
		SECURITY_RESULT decryptData(unsigned char* encryptedData, size_t encryptedDataLen, unsigned char* plainData, size_t* plainDataLen);
		SECURITY_RESULT decryptData(std::string encryptedString, std::string& plainString);


	private:
		unsigned char currentHostId;

};

}
#endif
