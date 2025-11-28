/*
 * CFGTableBinModel.cpp
 *
 *  Created on: 13 oct. 2017
 *      Author: RaudiS1
 */

#include "CFGTableBinModel.h"
#include "../TransactionData.h"
#include <log/liblog.h>
#include <map>
#include <sstream>


// jbf 20200618
#include "../Utils/Converter.h"
#include <sysinfo/sysinfo.h>

bool CFGTableBinModel::fill(core::Context* context){
	bool result = false;
	core::Table* table=NULL;
	std::stringstream sqlQuery;
	sqlQuery << "SELECT binLo, binHi, issuer FROM crBranding";

	std::map<std::string, StandardBinItem::VALUE_TYPE> values;
	values["TEXT"] 		= StandardBinItem::TEXT;
	values["NUMERIC"]	= StandardBinItem::NUMERIC;
	values["PIN"]	 	= StandardBinItem::PIN;
	values["MASKED"] 	= StandardBinItem::MASKED;
	values["SELECT"] 	= StandardBinItem::SELECT;
	values["PASSWORD"] 	= StandardBinItem::PASSWORD;
	values["RANGE"] 	= StandardBinItem::RANGE;

	if( (result = (context->getParamsDB()->executeSQL(sqlQuery.str(), &table) == core::Database::SUCCESS))) {
		while(table->moveNext()==core::Table::SUCCESS) {
			std::string binLo = table->getCurrentRow()->getFieldValue("binLo");
			std::string binHi = table->getCurrentRow()->getFieldValue("binHi");
			std::string issuer = table->getCurrentRow()->getFieldValue("issuer");
			this->addRow(StandardBinItem(binLo, binHi, issuer));
		}
		delete table;
		table = NULL;
	}
	return result;
}


/*
DROP TABLE "crBranding";

CREATE TABLE IF NOT EXISTS "crBranding" (
        `recID` INTEGER PRIMARY KEY AUTOINCREMENT,
        `binLo` varchar(10) NOT NULL,
        `binHi` varchar(10) NOT NULL,
        `issuer`        TEXT NOT NULL,
        `enabled`       INTEGER NOT NULL
);
*/

bool CFGTableBinModel::save(core::Context* context){
	bool result = false;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);

	LOGF_TRACE("CFGTableBinModel::save  count=%d", this->getRowCount());
	{
		std::stringstream sqlAQuery;
		
/*		// drop table
		sqlAQuery << "DROP TABLE \'crBranding\';";
		result = context->getParamsDB()->executeSQL(sqlAQuery.str()) == core::Database::SUCCESS;

		// re-create database
		sqlAQuery << "CREATE TABLE IF NOT EXISTS \'crBranding\' (";
		sqlAQuery << "   \'recID\'` INTEGER PRIMARY KEY AUTOINCREMENT, ";
		sqlAQuery << "   \'binLo\'` varchar(10) NOT NULL, ";
		sqlAQuery << "   \'binHi\'` varchar(10) NOT NULL, ";
		sqlAQuery << "   \'issuer\'` TEXT NOT NULL, ";
		sqlAQuery << "   \'enabled\'` INTEGER NOT NULL); ";
		result = context->getParamsDB()->executeSQL(sqlAQuery.str()) == core::Database::SUCCESS; */

		// delete records
		sqlAQuery << "DELETE FROM \'crBranding\';";
		result = context->getParamsDB()->executeSQL(sqlAQuery.str()) == core::Database::SUCCESS;
	}
	
	for(unsigned int i = 0; i < this->getRowCount(); i++){
		StandardBinItem currentItem = this->getRow(i);
		std::stringstream sqlQuery;
		sqlQuery << "INSERT INTO crBranding (binLo, binHi, issuer, enabled) VALUES (";
		sqlQuery << " \'" << currentItem.binLo << "\', ";
		sqlQuery << " \'" << currentItem.binHi << "\', ";
		sqlQuery << " \'" << currentItem.issuer << "\', "; 
		sqlQuery << " 1 );"; 
		//td->setTextVar("CF1_" + currentItem.name, currentItem.value);

		result = context->getParamsDB()->executeSQL(sqlQuery.str()) == core::Database::SUCCESS;
	}
	
	return result;
}


