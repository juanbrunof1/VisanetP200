#ifndef CORE_DATABASE_ROW_H_INCLUDED
#define CORE_DATABASE_ROW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <map>
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------


namespace core {

class Row {
	public:
		void clear();
		void setField(std::string key, std::string value);
		unsigned int getFieldCount();
		std::string getFieldValue(std::string key);


	private:
		friend class Table;

		Row();
		~Row();

		std::map <std::string, std::string> fields;

};

}

#endif
