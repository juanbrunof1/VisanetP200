// related header --------------------------------------------------------------------------------------
#include "Error.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------


using namespace core;

std::string Error::code="";
std::string Error::description="";

Error::~Error() {
}

Error::Error() {
}

void Error::setCode(std::string code) {
	Error::code = code;
	Error::description = "";
}
void Error::setDescription(std::string description) {
	Error::code = "";
	Error::description = description;
}


std::string Error::getCode() {
	return Error::code;
}

std::string Error::getDescription() {
	return Error::description;
}
