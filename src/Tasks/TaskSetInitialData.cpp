// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskSetInitialData.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../WorkflowIDs.h"
#include "../Utils/Converter.h"

// jbf 20200618
#include "../VSApplication.h"
//#include "../DBHelpers.h"
#include <sysinfo/sysinfo.h>


TaskSetInitialData::~TaskSetInitialData() {}

/**
 * @brief Used to set initial data. TrxType is set according to the current workflow but it may be changed later (SALE->SALE OFFLINE, for instance)
 * @param context
 * @return
 */
TaskSetInitialData::TASK_RESULT TaskSetInitialData::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	this->context = context;
	char sqlQuery[200];
	core::Table *table=NULL;
	core::WaitView waitView;
	TASK_RESULT result=FAILURE;

	sprintf(sqlQuery, "select authenticationKey from TERMINAL where recID = %d", 1);
	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) return FAILURE;
	if(table->moveNext()!=core::Table::SUCCESS) return FAILURE;
	td->setTextVar("authenticationKey",table->getCurrentRow()->getFieldValue("authenticationKey").c_str());

	td->trxDate = core::utils::getDate("MMDD");
	td->trxTime = core::utils::getTime();
	td->trxUUID = core::utils::getUUID();

	// Load Config Options
	std::string indexs[18] = {"0","1","2","3","4","5","6","7","8","9","10","11","12","13","14","15","16","17"};
	for(unsigned int i =  1; i <= 17; i++){
		td->setTextVar("CFO_REQUEST_P"+ indexs[i], this->getConfigValue("CFO_P" + indexs[i]));
		//LOGF_TRACE("CFO_REQUEST_P%s: %s === %d", indexs[i].c_str(), td->getTextVar("CFO_REQUEST_P"+indexs[i]).c_str(),(int)td->getTextVar("CFO_REQUEST_P"+indexs[i]).c_str()[0]);
	}
	td->configOptions  = Converter::HexToBit(Converter::AsciiToHex(td->getTextVar("CFO_REQUEST_P4")));
	LOGF_TRACE("td->configOptions = [%s]", td->configOptions.to_string().c_str());
	for (int i = 0; i < td->configOptions.size(); i++) {
		if (td->configOptions.test(i))
			LOGF_TRACE("td->configOptions[%d]: 1", i);
		else
			LOGF_TRACE("td->configOptions[%d]: 0", i);
	}


	// Load Config Extra Options
	if(this->context->getParamsDB()->executeSQL("select * from configExtra;", &table) ==Database::SUCCESS) {
		while(table->moveNext()==Table::SUCCESS){
			Row* currentRow = table->getCurrentRow();
			std::string name = currentRow->getFieldValue("name");
			std::string value = currentRow->getFieldValue("value");
			td->setTextVar("CF1_"+ name, value);
			LOGF_TRACE("CF1_%s = %s", name.c_str(), value.c_str());
		}

		delete table;
		table = NULL;
	}

	
	char aux[10];
	int ret_val = -1;
	std::string s1;

	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_USB_HIGH_POWER_MODE , 1);
	LOGF_TRACE("Set  ret_val = %d", ret_val);
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, 100);
	LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val);
	vfisysinfo::sysBeepNormal(100);
	sleep(3);

/* 	for(int index = 1; index < 8; index++) {
		ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, index);
		LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val);
		//vfisysinfo::sysBeepNormal(10 * index);
		sleep(1);
	}
 
	ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_USB_HIGH_POWER_MODE , 0);
	LOGF_TRACE("Set SYS_PROP_USB_HIGH_POWER_MODE ret_val = %d", ret_val);
 	for(int index = 1; index < 8; index++) {
		ret_val = vfisysinfo::sysSetPropertyInt(vfisysinfo::SYS_PROP_DISP_BACKLIGHT, index);
		LOGF_TRACE("Set SYS_PROP_DISP_BACKLIGHT ret_val = %d", ret_val);
		//vfisysinfo::sysBeepNormal(10 * index);
		sleep(1);
	}
*/
	// ret_val = vfisysinfo::sysSetPropertyString(vfisysinfo::SYS_PROP_TIME_ZONE_FROM_FILE, "/usr/share/zoneinfo/Etc/GMT-6");
	// LOGF_TRACE("Set SYS_PROP_TIME_ZONE_FROM_FILE ret_val = %d", ret_val);
	// ret_val = vfisysinfo::sysGetPropertyString(vfisysinfo::SYS_PROP_TIME_ZONE, s1);
	// LOGF_TRACE("Get SYS_PROP_TIME_ZONE ret_val = %d", ret_val);
	// LOGF_TRACE("Get SYS_PROP_TIME_ZONE s1 = %s", s1.c_str());

	// ret_val = vfisysinfo::sysSetPropertyString(vfisysinfo::SYS_PROP_TIME_ZONE_FROM_FILE, "");
	// LOGF_TRACE("Set SYS_PROP_TIME_ZONE_FROM_FILE ret_val = %d", ret_val);
	// ret_val = vfisysinfo::sysGetPropertyString(vfisysinfo::SYS_PROP_TIME_ZONE, s1);
	// LOGF_TRACE("Get SYS_PROP_TIME_ZONE ret_val = %d", ret_val);
	// LOGF_TRACE("Get SYS_PROP_TIME_ZONE s1 = %s", s1.c_str());

/* 	int r = 0;
    std::string zList;
    if( ( r = vfisysinfo::sysGetPropertyString( vfisysinfo::SYS_PROP_TIME_ZONE_LIST, zList ) ) == vfisysinfo::SYS_ERR_OK )
    {
        r = vfisysinfo::SYS_ERR_FAIL;
        vfiipc::JSObject json;
        json.load( zList );
        for( unsigned int i = 0; i < json.size(); i++ )
        {
			LOGF_TRACE("Get SYS_PROP_TIME_ZONE_LIST i = %d", i);
			LOGF_TRACE("std: [%s]", json[i]("std").getString().c_str());
			LOGF_TRACE("name: [%s]", json[i]("name").getString().c_str());
			LOGF_TRACE("soff: [%s]", json[i]("soff").getString().c_str());
			LOGF_TRACE("dst: [%s]", json[i]("dst").getString().c_str());
			LOGF_TRACE("doff: [%s]", json[i]("doff").getString().c_str());
			LOGF_TRACE("start: [%s]", json[i]("start").getString().c_str());
			LOGF_TRACE("end: [%s]", json[i]("end").getString().c_str());
            // if( json[ i ]( "soff" ).getString().compare( "UTC-07" ) == 0 )
            // {
            //     // Required time zone is found. Set time zone.
            //     r = vfisysinfo::sysSetPropertyString( vfisysinfo::SYS_PROP_TIME_ZONE, json[ i ]( "name" ).getString() );
            //     break;
            // }
        }
    }
    // if( r == vfisysinfo::SYS_ERR_OK )
    // {
    //     vfigui::uiConfirm( "confirm", "Time zone is set<br>" );
    // }
 */
	ret_val = vfisysinfo::sysGetPropertyString(vfisysinfo::SYS_PROP_PCI_REBOOT_TIME, s1);
	LOGF_TRACE("ret_val = %d", ret_val);
	LOGF_TRACE("s1length = %d", s1.length());
	std::string sTime;
	if (s1.length() < 8) {
		std::string s1=td->getTextVar("CF1_REBOOT_TIME").c_str();
		sTime = s1.substr(0,2) + ":" + s1.substr(2,2) + ":" + s1.substr(4,2);
		LOGF_TRACE("New PCI Reboot Time [%s]", sTime.c_str());
		ret_val = vfisysinfo::sysSetPropertyString(vfisysinfo::SYS_PROP_PCI_REBOOT_TIME, sTime.c_str());
		LOGF_TRACE("ret_val = %d", ret_val);
	}
	else {
		sTime = s1.substr(0,2) + s1.substr(3,2) + s1.substr(6,2);
	}
	LOGF_TRACE("sTime = %s", sTime.c_str());
	
	std::string sqlUpdateQuery;
	sqlUpdateQuery = "UPDATE configExtra SET value = \'" + sTime + "\' WHERE name = \'REBOOT_TIME\'";
	LOGF_TRACE("sqlUpdateQuery = [%s]", sqlUpdateQuery.c_str());
	td->setTextVar("CF1_REBOOT_TIME", sTime);
	ret_val = this->context->getParamsDB()->executeSQL(sqlUpdateQuery.c_str());
	LOGF_TRACE("ret_val %d", ret_val);

	unsigned int iTime = Converter::StrToInt<unsigned int>(sTime);
	sprintf(aux, "%d", iTime);
	sTime = aux;
	// update BD NO, update PciRebootTime
	std::string sBdTime = td->getTextVar("CF1_REBOOT_TIME");
	LOGF_TRACE("sBdTime = %s", sBdTime.c_str());
	int iBdTime = Converter::StrToInt<unsigned int>(sBdTime);
	LOGF_TRACE("iBdTime = %d, iTime = %d", iBdTime, iTime);

	VSApplication::instance()->setLocalTimeR(sTime);
	LOGF_TRACE("TaskSetInitialData --- szLocalTimeReboot [%s]", VSApplication::instance()->getLocalTimeR().c_str());
	// -o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o

	// Load crBranding
	if(this->context->getParamsDB()->executeSQL("select * from crBranding;", &table) ==Database::SUCCESS) {
		std::string varName="";
		while(table->moveNext()==Table::SUCCESS){
			int ii = 0;
			Row* currentRow = table->getCurrentRow();
			std::string xbinLo  = currentRow->getFieldValue("binLo");
			std::string xbinHi  = currentRow->getFieldValue("binHi");
			std::string xissuer = currentRow->getFieldValue("issuer");
			ii++;
			varName = "CRLO_" + Converter::NumberToString(ii);
			td->setTextVar(varName, xbinLo);
			LOGF_TRACE("%s = %s", varName.c_str(), xbinLo.c_str());
			varName = "CRHI_" + Converter::NumberToString(ii);
			td->setTextVar(varName, xbinHi);
			LOGF_TRACE("%s = %s", varName.c_str(), xbinHi.c_str());
			varName = "CRISS_" + Converter::NumberToString(ii);
			td->setTextVar(varName, xissuer);
			LOGF_TRACE("%s = %s", varName.c_str(), xissuer.c_str());
		}

		delete table;
		table = NULL;
	}

	return SUCCESS;
}


std::string TaskSetInitialData::getConfigValue(std::string columnName){
		std::string token="???";
		Table *table=NULL;
		Row* currentRow;
		if(this->context->getParamsDB()->executeSQL("select " + columnName + " from configOptions;", &table)!=Database::SUCCESS) goto end;
		if(table->moveNext()!=Table::SUCCESS) goto end;
		currentRow = table->getCurrentRow();
		token = currentRow->getFieldValue(columnName);

	end:
		if(table) delete table;
		return token;
}


// jbf 20200621
std::string TaskSetInitialData::getConfigXtraValue(std::string rName){
		std::string token="???";
		Table *table=NULL;
		Row* currentRow;
		if(this->context->getParamsDB()->executeSQL("select value from configExtra where name = " + rName + ";", &table)!=Database::SUCCESS) goto end;
		if(table->moveNext()!=Table::SUCCESS) goto end;
		currentRow = table->getCurrentRow();
		token = currentRow->getFieldValue("value");

	end:
		if(table) delete table;
		return token;
}