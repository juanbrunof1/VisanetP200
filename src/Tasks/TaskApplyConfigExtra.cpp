#include "TaskApplyConfigExtra.h"
#include <emv/btlv.h>
#include <emv/e2e_emv_ctls_serialize.h>
#include <emv/emv_ctls_interface.h>
#include <log/liblog.h>
#include <tec/tec.h>
#include "../Utils/Info.h"
#include "../Utils/Converter.h"
#include "../TransactionData.h"
#include "../VSApplication.h"

#include <sysinfo/sysinfo.h>
#include <sysinfo/vfisyspm.h>
#include <unistd.h>  //pgc 22May21

TaskApplyConfigExtra::TaskApplyConfigExtra(): core::Task("ApplyConfigExtra") {
	// TODO Auto-generated constructor stub

}

TaskApplyConfigExtra::~TaskApplyConfigExtra() {
	// TODO Auto-generated destructor stub
}

TaskApplyConfigExtra::TASK_RESULT TaskApplyConfigExtra::execute(core::Context *context){

	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	TASK_RESULT result= FAILURE;
	unsigned int VIDEO_VOLUME = Converter::StrToInt<unsigned int>(td->getTextVar("CF1_VIDEO_VOLUME"));
	unsigned int BEEP_VOLUME = Converter::StrToInt<unsigned int>(td->getTextVar("CF1_BEEP_VOLUME"));
	
	//jbf 20200617 
	std::string sAux = td->getTextVar("CF1_REBOOT_TIME");
	unsigned int REBOOT_TIME = Converter::StrToInt<unsigned int>(sAux);
	unsigned int LOCAL_REBOOT_TIME = Converter::StrToInt<unsigned int>(VSApplication::instance()->getLocalTimeR());
	LOGF_TRACE("REBOOT_TIME = [%s], LOCAL_REBOOT_TIME = [%s]", sAux.c_str(), VSApplication::instance()->getLocalTimeR().c_str());

	System::setDeviceVolume(90);
	LOGF_TRACE("VIDEO = %d  BEEP = %d, REBOOT_TIME = %d, LOCAL_REBOOT_TIME = %d", VIDEO_VOLUME, BEEP_VOLUME, REBOOT_TIME, LOCAL_REBOOT_TIME);
	VSApplication::instance()->setBeepVolume(BEEP_VOLUME);
	int ret_val = -1;
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_VOLUME, VIDEO_VOLUME);
	LOGF_TRACE("Set SYS_PROP_VOLUME ret_val = %d", ret_val);
	
	//jbf 20200617 update
	VSApplication::instance()->setLocalTimeR(sAux);
	
	//jbf 20200617
	if (LOCAL_REBOOT_TIME != REBOOT_TIME) {
	// **************************************************************************************
	LOGF_TRACE("LOCAL_REBOOT_TIME is diferent to REBOOT_TIME, so, set REBOOT PCI TIME");
	//jbf tempo sleep(1);
          sleep(1);	
	
/*	
	// Init Library ADK-SYS-PM
	vfisyspm::vfisyspmError pmret = vfisyspm::sys_Init();
	sleep(1);
	LOGF_TRACE("pmret = sys_Init() = %d", (int)pmret);
	
	// get current Pci Reboot Time
	vfisyspm::vfisyspm_DateTime currentRebootTime;
	pmret = vfisyspm::sys_GetPciRebootTime(&currentRebootTime);
	sleep(1);
	LOGF_TRACE("pmret = sys_GetPciRebootTime() = %d", (int)pmret);
	LOGF_TRACE("currentRebootTime = %02d %02d %02d", currentRebootTime.tm_hour, currentRebootTime.tm_min, currentRebootTime.tm_sec);
	
	// Set a new value for Pci Reboot Time
	vfisyspm::vfisyspm_DateTime rebootTime;
	rebootTime.tm_hour= 02;
	rebootTime.tm_min = 02;
	rebootTime.tm_sec = 02;
	vfisyspm::vfisyspmError returnCode = vfisyspm::sys_SetPciRebootTime(&rebootTime);	
	sleep(1);
	LOGF_TRACE("returnCode = sys_SetPciRebootTime() = %d", (int)returnCode);

	// de-Init library ADK-SYS-PM
	pmret = vfisyspm::sys_Deinit();
	sleep(1);
	LOGF_TRACE("pmret = sys_Deinit() = %d", (int)pmret);
*/
	
	char aux[10];
	sprintf(aux, "%06d", REBOOT_TIME);
	std::string s1=aux;
	std::string sTime = s1.substr(0,2) + ":" + s1.substr(2,2) + ":" + s1.substr(4,2);
	LOGF_TRACE("New PCI Reboot Time [%s]", sTime.c_str());
	int ret_val=-1;
	//ret_val = vfisysinfo::sysSetPropertyString(vfisysinfo::SYS_PROP_PCI_REBOOT_TIME,"02:02:02");
	ret_val = vfisysinfo::sysSetPropertyString(vfisysinfo::SYS_PROP_PCI_REBOOT_TIME, sTime.c_str());
	LOGF_TRACE("ret_val = %d", ret_val);

	// **************************************************************************************
	}

	result = SUCCESS;
	return result;
}
