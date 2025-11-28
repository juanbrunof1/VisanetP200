#include "Info.h"
#include <string>
#include <cstring>
#include <log/liblog.h>
#include <html/gui.h>
#include <sys/time.h>

#ifdef _VRXEVO
	#include <svc.h>
#else
	#include <svcmgr/svc_sysinfo.h>
    #include <svcmgr/svc_sound.h>
	#include <platforminfo_api.h>
#endif

///* jbf tempo
namespace Capability{

        bool hasInternalPrinter(){
			#ifdef _VRXEVO
        		char buf;
        	    SVC_INFO_PRNTR(&buf);
        	    return ((buf > '0') && (buf <= '9'))
			#else
				long unsigned int rsize = 0;
				PI_printer_info_st printer_info;
				platforminfo_get(PI_PRINTER_INFO, &printer_info, sizeof(printer_info), &rsize);
				return printer_info.exist;
			#endif
        }

        bool hasColorScreen(){
        	int value;
        	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_SUPPORTS_COLOR_DISPLAY, &value);
        	return value == 1;
        }

        bool hasMagstripeReader(){
			#ifdef _VRXEVO
				char buf;
				SVC_INFO_MAG(&buf);
				return (buf != 0);
			#else
				long unsigned int rsize = 0;
				PI_msr_info_st msr_info;
				platforminfo_get(PI_MSR_INFO, &msr_info, sizeof(msr_info), &rsize);
				return msr_info.exist;
			#endif
        }

        bool hasTouchScreen() {
			int value;
			vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_SUPPORTS_TOUCH, &value);
			return value == 1;
		}

		 bool hasPhysicalLEDs(){
			#ifdef _VRXEVO
			 	 return false;
			#else
				 PI_ctls_info_st info;
				 unsigned long size;
				 std::string name = System::getDeviceName();

				 if( name.find("VX820")  != std::string::npos &&
				    (name.find("VX520")  != std::string::npos && hasColorScreen()) &&
					 name.find("VX675")  != std::string::npos &&
					 name.find("P400")   != std::string::npos &&
					 name.find("P200")   != std::string::npos &&
					 name.find("F200")   != std::string::npos)
					 return false;

				 if(name.find("Mx925") != std::string::npos){
					 if(platforminfo_get(PI_CTLS_INFO,&info,sizeof(info),&size)==PI_OK){
						if(info.config_id == 0x40){
							return false;
						}
					}
				 }
				 return true;
			#endif
        }


        bool hasSignatureCapture(){
        	 int value;
			 vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_SUPPORTS_SIGCAP, &value);
			 return value == 1;
        }


}



namespace System{

	std::string getDevicePartNumber(){
		#ifdef _VRXEVO
			char partNumber[32];
			int r = SVC_INFO_PARTNO_EXT(partNumber, 32);
			partNumber[31] = '\0';
			return std::string(partNumber);
		#else
			struct MIBInfo_s *mib = sysinfo_MIB();
			return std::string(mib->partNumber);
		#endif
	}

	DEVICE_MODEL getDeviceModel(){
		 DEVICE_MODEL model;
		 std::string name = getDeviceName();
		 for(unsigned int i = 0; i < DEVICES_SIZE; i++){
			 if(name.find(DEVICES[i]) != std::string::npos){
				 model = DEVICE_MODEL(i);
				 break;
			 }
		 }
		 return model;
	}

	std::string getDeviceName(){
		#ifdef _VRXEVO
			char model[32];
			int r = SVC_INFO_MODELNO_EXT(partNumber, 32);
			model[31] = '\0';
			return std::string(model);
		#else
			std::string model;
			struct platform_s info = sysinfo_platform();
			model = info.model;
			return model;
		#endif

		//vfigui::uiGetPropertyString(vfigui::UI_DEVICE_MODEL, model);
	}


   	void setDeviceVolume(int volume){
   		sound_volume(volume);
   	}

   	int getDeviceVolume(){
   		return sound_volume(90);
   	}
}


namespace Properties{

}


namespace DateTime{
	long getCurrentMilliSeconds(){
		struct timeval tp;
		gettimeofday(&tp, NULL);
		long ms = tp.tv_sec * 1000 + tp.tv_usec / 1000;
		return ms;
	}
}
