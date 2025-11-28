/*
 * CFGTableModel.cpp
 *
 *  Created on: 13 oct. 2017
 *      Author: RaudiS1
 */

#include "CFGTableModel.h"
#include "../TransactionData.h"
#include <log/liblog.h>
#include <map>
#include <sstream>


// jbf 20200618
#include "../Utils/Converter.h"
#include <sysinfo/sysinfo.h>

bool CFGTableModel::fill(core::Context* context){
	bool result = false;
	core::Table* table=NULL;
	std::stringstream sqlQuery;
	sqlQuery << "SELECT name, value, type FROM configExtra";

	std::map<std::string, StandardItem::VALUE_TYPE> values;
	values["TEXT"] 		= StandardItem::TEXT;
	values["NUMERIC"]	= StandardItem::NUMERIC;
	values["PIN"]	 	= StandardItem::PIN;
	values["MASKED"] 	= StandardItem::MASKED;
	values["SELECT"] 	= StandardItem::SELECT;
	values["PASSWORD"] 	= StandardItem::PASSWORD;
	values["RANGE"] 	= StandardItem::RANGE;
	
	//JBF 20200627
	//CFGTableModel::prepareRebootTime(context);
	{
/*	
		int ret_val = -1;
		std::string s1;
		
		ret_val = vfisysinfo::sysGetPropertyString(vfisysinfo::SYS_PROP_PCI_REBOOT_TIME, s1);
		LOGF_TRACE("ret_val = %d", ret_val);
		std::string sTime = s1.substr(0,2) + s1.substr(3,2) + s1.substr(6,2);
		LOGF_TRACE("sTime = %s", sTime.c_str());	
		unsigned int iTime = Converter::StrToInt<unsigned int>(sTime);
		std::string sTime2 = "";
		bool boCopy = false;
		for (int ii=0, jj=0 ; ii<sTime.length() ; ii++) { 
			if(sTime[ii] != '0') boCopy = true;
			if (boCopy) sTime2[jj++] = sTime[ii];
		}
		// update BD
		core::Table *table2=NULL;
		if(context->getParamsDB()->executeSQL("select * from configExtra;", &table2) == Database::SUCCESS) {
			std::string sUpdCommand = "UPDATE configExtra SET value=\'" + sTime2 + "\' WHERE name=\'REBOOT_TIME\';";
			LOGF_TRACE("sUpdCommand = %s", sUpdCommand.c_str());
			if(context->getParamsDB()->executeSQL(sUpdCommand, &table2) == Database::SUCCESS) {
			
				LOGF_TRACE("UPDATE Applied!!");
			}
		}
		delete table2;
		table2 = NULL;
*/		
		/*
		core::Table *table3=NULL;
		if(context->getParamsDB()->executeSQL("select * from configExtra;", &table3) ==Database::SUCCESS) {			
			while(table3->moveNext()==Table::SUCCESS){
				Row* currentRow = table3->getCurrentRow();
				std::string name = currentRow->getFieldValue("name");
				std::string value = currentRow->getFieldValue("value");
				
				LOGF_TRACE("CF1_%s = %s", name.c_str(), value.c_str());
			}
		}
		
		delete table3;
		table3 = NULL;
		*/
	}

	if( (result = (context->getParamsDB()->executeSQL(sqlQuery.str(), &table) == core::Database::SUCCESS))) {
		while(table->moveNext()==core::Table::SUCCESS) {
			std::string name = table->getCurrentRow()->getFieldValue("name");
			std::string value = table->getCurrentRow()->getFieldValue("value");
			StandardItem::VALUE_TYPE type = values[table->getCurrentRow()->getFieldValue("type")];
			this->addRow(StandardItem(name, value, type));
		}
		delete table;
		table = NULL;
	}
	return result;
}


bool CFGTableModel::save(core::Context* context){
	bool result = false;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

	for(unsigned int i = 0; i < this->getRowCount(); i++){
		StandardItem currentItem = this->getRow(i);
		std::stringstream sqlQuery;
		sqlQuery << "UPDATE configExtra";
		sqlQuery << " SET value = \'" << currentItem.value << "\'";
		sqlQuery << " WHERE name = \'" << currentItem.name << "\'";

		td->setTextVar("CF1_" + currentItem.name, currentItem.value);

		result = context->getParamsDB()->executeSQL(sqlQuery.str()) == core::Database::SUCCESS;
	}
	return result;
}


