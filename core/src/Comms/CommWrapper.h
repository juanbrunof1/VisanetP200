#ifndef CORE_COMMS_COMMWRAPPER_H_INCLUDED
#define CORE_COMMS_COMMWRAPPER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <ipc/jsobject.h>
#include <com/libcom.h>
// project headers -------------------------------------------------------------------------------------

#ifdef _VRXEVO
#define NETWORK_PROFILE_FILENAME "network_profile.xml"
#define CONNECTION_PROFILE_FILENAME "connection_profile.xml"
#else
#define NETWORK_PROFILE_FILENAME "flash/network_profile.xml"
#define CONNECTION_PROFILE_FILENAME "flash/connection_profile.xml"
#endif


namespace core {

class CommWrapper {
	public:

		typedef enum  	{	SUCCESS=0,
							FAILURE=1,
							TIMEOUT=2}  COMM_RESULT;

		typedef enum	{	UNDEF=0	,
							ETHE	,
							DIALUP	,
							SERIAL1	,
							SERIAL2	,
							WIFI	,
							GPRS	,
							BT		}	COMM_MEDIA;
		virtual ~CommWrapper();

		COMM_RESULT init();

		COMM_RESULT connect(std::string ip,
							unsigned short port,
							std::string protocol,
							std::string caCertFile,
							std::string protVersion,
							std::string cipherList,
							int policy,
							std::string phoneNumber,
							bool useDialBackup,
							std::string mdmDialMode,
							std::string  mdmDialType,
							std::string mdmModulation,
							std::string  mdmFastConnect,
							std::string  mdmBlindDial,
							std::string mdmErrorCorrection,
							std::string mdmDataCompression,
							bool sync);


		COMM_RESULT waitAsync();

		COMM_RESULT disconnect();

		COMM_RESULT send(const void *data, size_t len);
		COMM_RESULT receive(void *data, size_t maxLen, size_t *bytesRead);

		int getBSDSocket();

		void setConnTOUT(unsigned long connTOUT);
		void setRespTOUT(unsigned long respTOUT);
		void setTcpHeader4(bool use4);
		void setTcpNoHeader(bool noHrd);

		bool isMediaSupported(COMM_MEDIA media);
		//bool setCurrentMedia(COMM_MEDIA media);
		COMM_MEDIA getCurrentMedia();

		COMM_RESULT attachNetwork(bool asyn);
		COMM_RESULT checkNetworkStatus();


		COMM_RESULT applyNetworkSettings (	std::string media,
											std::string name,
											bool autoStart,
											unsigned long tout,
											int dhcpEnabled,
											std::string localIP,
											std::string netmask,
											std::string gateway,
											std::string dns1,
											std::string dns2,
											std::string gprsAuth,
											std::string gprsAPN,
											std::string gprsUser,
											std::string gprsPWD,
											std::string gprsPIN,
											std::string wifissid,
										    std::string wifikey_mgmt,
										    std::string wifipsk,
										    bool preConfig);

		std::string getLocalIP();

		void NetworkSetCallback();
		static int getNetworkType();
		static int getNetworkEvent();
		static int  getErrorCode();

		COMM_RESULT scanWifiNetworks(vfiipc::JSObject& jsobj);


	private:
		friend class Application;
		CommWrapper();

		static int inTypeNetwork;
		static int inNwEvent;
		com_NetworkHandle *networkHandle;
		com_ConnectHandle *connectionHandle;


		bool isCritical(enum com_ErrorCodes com_errno);
		void createConnectionProfile (	std::string ip,
										unsigned short port,
										unsigned long tout,
										std::string protocol,
										std::string caCertFile,
										std::string protVersion,
										std::string cipherList,
										int policy,
										std::string phoneNumber,
										bool useDialBackup,
										std::string mdmDialMode,
										std::string  mdmDialType,
										std::string mdmModulation,
										std::string  mdmFastConnect,
										std::string  mdmBlindDial,
										std::string mdmErrorCorrection,
										std::string mdmDataCompression
									 );

		COMM_RESULT receiveModem(void *data, size_t maxLen, size_t *bytesRead);
		COMM_RESULT receiveTCP(void *data, size_t maxLen, size_t *bytesRead);


		static void comNetworkStatus (com_NetworkEvent event, com_NetworkType type, const void *data, void *priv,  com_ErrorCodes com_errno);
		bool isAsync;

		unsigned long connTOUT;
		unsigned long respTOUT;
		bool tcpHeader4;
		bool tcpNoHeader;

		COMM_MEDIA currentMedia;

		//Control Status Error comm
		static int  gcom_errno;



	};

}

#endif
