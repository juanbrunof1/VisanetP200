/*
 * System.h
 *
 *  Created on: 26 oct. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_UTILS_INFO_H_
#define SRC_UTILS_INFO_H_
#include <string>


namespace Capability{

        bool hasInternalPrinter();

        bool hasColorScreen();

        bool hasMagstripeReader();

        bool hasTouchScreen();

        bool hasPhysicalLEDs();

        bool hasSignatureCapture();
}


namespace System{

	typedef enum {
			 VX520c 	= 0,
			 VX680  	= 1,
			 VX675  	= 2,
			 VX690  	= 3,
			 VX820  	= 4,
			 VX825 		= 5,
			 V200c 		= 6,
			 V240		= 7,
			 V240m		= 8,
			 P200		= 9,
			 P400		= 10,
			 V400		= 11,
			 V400m		= 12,
			 M400		= 13,
			 E355		= 14,
			 E265		= 15,
			 E285		= 16,
			 C680		= 17,
			 Mx925_PCI3	= 18,
			 Mx925_PCI4	= 19,
			 Mx915		= 20
       	} DEVICE_MODEL;

       	static const unsigned int DEVICES_SIZE = 40;

       	static std::string  DEVICES[DEVICES_SIZE] = {
			 "VX520c",
			 "VX680",
			 "VX675",
			 "VX690",
			 "VX820",
			 "VX825",
			 "V200c",
			 "V240",
			 "V240m",
			 "P200",
			 "P400",
			 "V400",
			 "V400m",
			 "M400",
			 "E355",
			 "E265",
			 "E285",
			 "C680",
			 "Mx925",
			 "Mx925",
			 "Mx915"
		};

		DEVICE_MODEL getDeviceModel();

		std::string getDeviceName();

       	std::string getDevicePartNumber();

       	void setDeviceVolume(int volume = 50);

       	int getDeviceVolume();
}

namespace Properties{

}


namespace DateTime{
	long getCurrentMilliSeconds();
}
#endif /* SRC_UTILS_INFO_H_ */
