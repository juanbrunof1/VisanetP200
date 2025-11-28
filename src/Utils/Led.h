/*
 * Led.h
 *
 *  Created on: 27 set. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_UTILS_LED_H_
#define SRC_UTILS_LED_H_

//jbf tempo #include "svcmgr/svc_led.h"
#include "svcmgr/svc_led.h"
#include <emv/emv_ctls_interface.h>
#include "Info.h"

class Led
{
public:
	static void On(){
		if(Capability::hasPhysicalLEDs()){
			EMV_CTLS_LED_SetMode(CONTACTLESS_LED_MODE_OFF);
		}
		else{
			EMV_CTLS_LED_SetMode(CONTACTLESS_LED_MODE_EMV);
		}
		EMV_CTLS_LED(CONTACTLESS_LED_FIRST, CONTACTLESS_LED_ON);
		EMV_CTLS_ApplyConfiguration(CTLS_APPLY_CFG_ALL);
	}

	static void Off(){
		EMV_CTLS_LED_SetMode(CONTACTLESS_LED_MODE_OFF);
	}
};

#endif /* SRC_UTILS_LED_H_ */
