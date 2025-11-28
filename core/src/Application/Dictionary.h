#ifndef CORE_APPLICATION_DICTIONARY_H_INCLUDED
#define CORE_APPLICATION_DICTIONARY_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <map>
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../Database/database.h"

namespace core {

class Dictionary {
	public:
		typedef enum  {SUCCESS=0, FAILURE=1}  DICTIONARY_RESULT;
		DICTIONARY_RESULT open(std::string fileName);
		std::string getToken(std::string key);
		DICTIONARY_RESULT setToken(std::string key, std::string value);
		std::string getActiveLanguage();
		std::map<int, std::string> getLanguages();
		DICTIONARY_RESULT setActiveLanguage(std::string language);
		Database *getDatabase();
	private:
		Database db;
		std::string activeLanguage;

};

}
#endif
