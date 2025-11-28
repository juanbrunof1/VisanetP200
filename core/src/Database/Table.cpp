// related header --------------------------------------------------------------------------------------
#include "Table.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <algorithm>
#include <map>
#include <unistd.h>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
#include <sqlite/sqlite3.h>
// project headers -------------------------------------------------------------------------------------
#include "row.h"

using namespace core;

Table::Table(sqlite3 *DBConn) {
	this->statement = NULL;
	this->DBConn = DBConn;
}

Table::~Table() {
	this->currentRow.clear();
	if(this->statement) {
		sqlite3_finalize(this->statement);
		this->statement = NULL;
	}
};


/**
 *
 * @param DBConn
 * @param query
 * @return
 */
Table::TABLE_RESULT Table::open(std::string query) {

	if(!this->DBConn) return FAILURE;

	if(this->statement) {
		sqlite3_finalize(this->statement);
		this->statement = NULL;
	}

	int res = sqlite3_prepare_v2(this->DBConn, query.c_str(), -1, &this->statement, 0);

	if(res != SQLITE_OK) {
		//LOGF_TRACE("ERROR = %d in %s, %d", res, __FILE__, __LINE__);
		return FAILURE;
	}

	return SUCCESS;
}

/**
 *
 * @return
 */
Table::TABLE_RESULT Table::moveNext() {
	int res;
	std::string temp;

	if(!this->statement) return FAILURE;

	res = sqlite3_step(this->statement);
	if(res!=SQLITE_ROW) {
		//LOGF_TRACE("ERROR %d (%s)", sqlite3_errcode(this->DBConn), 	sqlite3_errmsg(this->DBConn));
		return FAILURE;
	}

	this->currentRow.clear();
	int cols = sqlite3_column_count(this->statement);
	for (int i=0; i<cols; i++) {
		temp = sqlite3_column_name(this->statement, i);
		std::transform(temp.begin(), temp.end(), temp.begin(), tolower);
		if(sqlite3_column_text(this->statement,i)==NULL) {
			this->currentRow.setField(temp, "");
		}
		else {
			this->currentRow.setField(temp, (char*)sqlite3_column_text(this->statement, i));
		}

	}

	return SUCCESS;
}


/**
 *
 * @return
 */
Row* Table::getCurrentRow() {
	return &this->currentRow;
}



