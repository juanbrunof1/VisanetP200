#ifndef CORE_APPLICATION__ERROR_H_INCLUDED
#define CORE_APPLICATION__ERROR_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

namespace core {


class Error {
	public:
		virtual ~Error();
		Error();
		static void setCode(std::string code);
		static void setDescription(std::string description);
		static std::string getCode();
		static std::string getDescription();
	private:
		static std::string code;
		static std::string description;

};

}

#endif
