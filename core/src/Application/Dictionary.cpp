// related header --------------------------------------------------------------------------------------
#include "Dictionary.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
#include <sstream>
// project headers -------------------------------------------------------------------------------------

using namespace core;


Dictionary::DICTIONARY_RESULT Dictionary::open(std::string fileName) {
	Table *table=NULL;

	int res=this->db.openDB(fileName);
    if(res!=core::Database::SUCCESS) return FAILURE;

    if(this->db.executeSQL("select * from LANGUAGES where ACTIVE=1;", &table)!=Database::SUCCESS) return FAILURE;
    if(table->moveNext()!=core::Table::SUCCESS) {
    	delete table;
    	LOGF_TRACE("NO ACTIVE LANGUAGE!!!");
    	return FAILURE;
    }
    this->activeLanguage = table->getCurrentRow()->getFieldValue("id");
    LOGF_TRACE("ACTIVE LANGUAGE = %s", this->activeLanguage.c_str());
    delete table;
    return SUCCESS;
}

std::string Dictionary::getToken(std::string key) {
	std::string token="???";
	Table *table=NULL;
	Row* currentRow;
	std::string tableName;

	if(key.compare(0,5, "core_")==0) tableName = "CORE";
	else tableName = "CUSTOM";

	if(this->db.executeSQL("select " + this->activeLanguage + " from " + tableName +  " where key='" + key + "';", &table)!=Database::SUCCESS) goto end;
	if(table->moveNext()!=Table::SUCCESS) goto end;
	currentRow = table->getCurrentRow();
	token = currentRow->getFieldValue(this->activeLanguage);

end:
	if(table) delete table;
	return token;
}

std::string Dictionary::getActiveLanguage() {
	return this->activeLanguage;
}


Dictionary::DICTIONARY_RESULT Dictionary::setToken(std::string key, std::string value){
	std::stringstream sqlQuery;
	std::string tableName;
	bool newKey = false;
	Table* table=NULL;

	if(key.compare(0,5, "core_")==0) tableName = "CORE";
	else tableName = "CUSTOM";

	if(this->db.executeSQL("select " + this->activeLanguage + " from " + tableName +  " where key='" + key + "';", &table)!=Database::SUCCESS) return FAILURE;
	if(table->moveNext()!=Table::SUCCESS) newKey = true;

	if(newKey){
		sqlQuery << "INSERT INTO " << tableName;
		sqlQuery << " (key, " << this->activeLanguage << ")";
		sqlQuery << " VALUES (\'" << key << "\', \'" << value << "\')";
	}else{
		sqlQuery << "UPDATE " << tableName;
		sqlQuery << " SET " << this->activeLanguage <<" = \'" << value << "\'";
		sqlQuery << " WHERE key = \'" << key << "\'";
	}

	if(table) {
		delete table;
		table = NULL;
	}
	return this->db.executeSQL(sqlQuery.str()) == core::Database::SUCCESS ? SUCCESS : FAILURE;
}

Dictionary::DICTIONARY_RESULT Dictionary::setActiveLanguage(std::string language) {
	int res;
	res = this->db.executeSQL("update languages set active = 0;");
	if(res!=SUCCESS) return FAILURE;
	res = this->db.executeSQL("update languages set active = 1 where id='"+language+"';");
	if(res!=SUCCESS) return FAILURE;
	this->activeLanguage = language;
	return SUCCESS;
}

std::map<int, std::string> Dictionary::getLanguages() {
	std::map<int, std::string> languages;
	Table *table=NULL;
	char sqlQuery[200];

	sprintf(sqlQuery, "select * from LANGUAGES order by ID;");
	if(this->db.executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) return languages;
	while(table->moveNext()==core::Table::SUCCESS) {
		languages[atoi(table->getCurrentRow()->getFieldValue("recID").c_str())] = table->getCurrentRow()->getFieldValue("id");
	}
	delete table;
	return languages;

}
