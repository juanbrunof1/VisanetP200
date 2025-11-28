// related header --------------------------------------------------------------------------------------
#include "Database.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <sys/stat.h>
#include <unistd.h>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
#include <sqlite/sqlite3.h>
// project headers -------------------------------------------------------------------------------------
#include "..\utils\utils.h"



using namespace core;

Database::Database() {
	this->DBConn = NULL;
}

Database::~Database() {
	if(!this->DBConn) return;
	sqlite3_close(this->DBConn);
}


/**
 *
 * @param DBName
 * @return
 */
Database::DB_RESULT Database::openDB(std::string DBName) {
	int res;

	res=access(DBName.c_str(), R_OK|W_OK);
	if(res!=0) return FAILURE;

	res = sqlite3_open(DBName.c_str(), &this->DBConn);
	if(res!=SQLITE_OK) {
		LOGF_TRACE("ERROR = %d in %s, %d", res, __FILE__, __LINE__);
		return(FAILURE);
	}

	dbFileName = DBName;

	return SUCCESS;
}

/**
 *
 */
void Database::closeDB() {
	if(!this->DBConn) return;
	LOGF_TRACE("sqlite3_close = %d", sqlite3_close(this->DBConn));
	this->DBConn = NULL;
}


Database::DB_RESULT Database::executeSQL(std::string query) {
	int res;
	char *ErrMsg=NULL;

	LOGF_TRACE("SQL statement = %s", query.c_str());

	if(!this->DBConn) return FAILURE;

	res = sqlite3_exec(this->DBConn, query.c_str(), NULL, 0, &ErrMsg);

	LOGF_TRACE("EXECUTE = %d", res);

	if(res!=SQLITE_OK) {
		return FAILURE;
	}

	return SUCCESS;

}

Database::DB_RESULT Database::executeSQL(std::string query, Table *t) {
	*t=NULL;

//	LOGF_TRACE("SQL statement = %s", query.c_str());

	if(!this->DBConn) return FAILURE;
	t = new Table();
	t->DBConn = this->DBConn;
	t->open(query);

	return SUCCESS;

}


Database::DB_RESULT Database::executeSQL(std::string query, Table **t) {
	*t=NULL;

//	LOGF_TRACE("SQL statement = %s", query.c_str());

	if(!this->DBConn) return FAILURE;
	*t = new Table(this->DBConn);
	(*t)->open(query);

	return SUCCESS;

}

Database::DB_RESULT Database::vacuum() {
	unsigned long startTime;
	struct stat buffer;

	if(!this->DBConn) return FAILURE;

	this->closeDB();
	if(this->openDB(this->dbFileName)!=SUCCESS) return FAILURE;

	if(stat(this->dbFileName.c_str(), &buffer)==0)
		LOGF_TRACE("DB size before vacuum = %ld", buffer.st_size);

	startTime = utils::getTickCount();
	if(this->executeSQL("VACUUM")!=SUCCESS) return FAILURE;

	LOGF_TRACE("Vacuum took = %ld ms", utils::getTickCount() - startTime);

	if(stat(this->dbFileName.c_str(), &buffer)==0)
			LOGF_TRACE("DB size after vacuum = %ld", buffer.st_size);

	return SUCCESS;
}

