#ifndef CORE_DATABASE_DATABASE_H_INCLUDED
#define CORE_DATABASE_DATABASE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <sqlite/sqlite3.h>
// project headers -------------------------------------------------------------------------------------
#include "Table.h"


namespace core {

class Database {
	public:
		typedef enum  	{	SUCCESS=0,
							FAILURE=1 		}  DB_RESULT;

		Database();
		virtual ~Database();

		DB_RESULT openDB(std::string DBName);
		void closeDB();

		DB_RESULT executeSQL(std::string query);
		DB_RESULT executeSQL(std::string query, Table *table);
		DB_RESULT executeSQL(std::string query, Table **t);
		DB_RESULT vacuum();

	private:
		sqlite3 *DBConn;
		std::string dbFileName;


};

}

#endif
