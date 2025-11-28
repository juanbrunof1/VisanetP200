#ifndef CORE_DATABASE_TABLE_H_INCLUDED
#define CORE_DATABASE_TABLE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <map>
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <sqlite/sqlite3.h>
// project headers -------------------------------------------------------------------------------------
#include "row.h"


namespace core {

class Table {
	public :
		typedef enum  	{	SUCCESS=0,
							FAILURE=1 		}  TABLE_RESULT;
		Table(sqlite3 *DBConn = NULL);
		~Table();

		Row* getCurrentRow();
		TABLE_RESULT moveNext();


	private:
		friend class Database;


		TABLE_RESULT open(std::string query);


		sqlite3 *DBConn;
		sqlite3_stmt *statement;
		core::Row currentRow;

};

}

#endif
