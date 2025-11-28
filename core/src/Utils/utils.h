#ifndef CORE_UTILS_UTILS_H_INCLUDED
#define CORE_UTILS_UTILS_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------


namespace core {
	namespace utils {
		unsigned long getTickCount();
		std::string convertHexToASCII(unsigned char *input, size_t inputLen);
		void convertASCII2Hex(std::string value, unsigned char*, size_t* len);
		void convertASCII2BCD(std::string value, unsigned char *output);
		std::string getTime();
		std::string getDate(std::string format);
		std::string getUUID();
		void trim(std::string& value);
		int getScreenHeight();
		std::string formatAmount(std::string currCode, std::string amount);
		std::string getTagFromTLV(std::string tag, std::string buffer, size_t tagsSize);
		std::string getTagsFrom55(std::string tag, std::string &buffer, size_t tagsSize);
		void sysRestart();
		std::string getTerminalSerialNumber();
		bool checkLuhn(const std::string &acctNumber);
		int getLastDayOfMonth(unsigned char month, unsigned int year);
		unsigned short crc16(const unsigned char* data, size_t len);
		std::string nullToEmpty(char* data);
		bool iEquals(const std::string str1, const std::string str2);
		bool isCtlsCapable();
		unsigned char calculateLRC(unsigned char* input, size_t len);
		bool lowResolution();

	}
}
#endif
