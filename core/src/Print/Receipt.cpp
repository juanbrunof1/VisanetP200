// related header --------------------------------------------------------------------------------------
#include "Receipt.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <html/prt.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------



using namespace core;


std::string Receipt::getVarValue(std::string varName) {
	return this->values[varName];
}

void Receipt::setVarValue(std::string varName, std::string varValue) {
	this->values[varName] = varValue;
}

vfihtml::stringmap Receipt::getValues() {
	return this->values;
}

void Receipt::setHeaderTemplateName(std::string headerTemplateName) {
	this->headerTemplateName = headerTemplateName;
}

void Receipt::setBodyTemplateName(std::string bodyTemplateName) {
	this->bodyTemplateName = bodyTemplateName;
}

void Receipt::setFooterTemplateName(std::string footerTemplateName) {
	this->footerTemplateName = footerTemplateName;
}

std::string Receipt::getHeaderTemplateName() {
	return this->headerTemplateName;
}

std::string Receipt::getBodyTemplateName() {
	return this->bodyTemplateName;
}

std::string Receipt::getFooterTemplateName() {
	return this->footerTemplateName;
}

