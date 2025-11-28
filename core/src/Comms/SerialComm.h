#ifndef CORE_COMMS_SERIALCOMM_H_INCLUDED
#define CORE_COMMS_SERIALCOMM_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <com/libcom.h>
// project headers -------------------------------------------------------------------------------------
#ifdef _VRXEVO
#define SERIAL_PROFILE_FILENAME "serial_profile.xml"
#else
#define SERIAL_PROFILE_FILENAME "flash/serial_profile.xml"
#endif
namespace core {

class SerialComm {
	public:
		typedef enum  	{	SUCCESS=0,
							FAILURE=1,
							TIMEOUT=2}  COMM_RESULT;

		COMM_RESULT open(std::string serialMedia, std::string type, int timeout, std::string baudRate, std::string parity, int dataBits,
				int stopBits, std::string flowControl);
		COMM_RESULT close();
		COMM_RESULT send(const void *data, size_t len, unsigned char startChar, unsigned char stopChar, bool useLenHeader, bool calculateLRC);
		COMM_RESULT receive(void *data, size_t maxLen, unsigned char startChar, unsigned char stopChar, bool useLenHeader, bool useLRC, unsigned long tout, unsigned char retries, size_t *bytesRead);
		COMM_RESULT sendACK();
		COMM_RESULT waitACK(unsigned long tout);
		COMM_RESULT sendEOT();

	protected:
		com_ConnectHandle *connectionHandle;
		int waitForData(int writeable, unsigned int timeout);
		void createSerialProfile(std::string serialMedia, std::string type, int timeout, std::string baudRate, std::string parity, int dataBits,
				int stopBits, std::string flowControl);
};

}


#endif
