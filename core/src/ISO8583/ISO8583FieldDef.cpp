// related header --------------------------------------------------------------------------------------
#include "ISO8583FieldDef.h"
// c/c++ system headers --------------------------------------------------------------------------------

// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------

using namespace core;


ISO8583FieldDef::ISO8583FieldDef(ISO8583Bits id, ISO8583FieldEncoding encoding, size_t len) : id(id), encoding(encoding), len(len) {
}

ISO8583FieldDef::ISO8583FieldDef(ISO8583Bits id, ISO8583FieldEncoding encoding, size_t len, std::string name) : id(id), encoding(encoding), len(len), name(name) {
}

ISO8583FieldDef::ISO8583FieldDef() {
	len = 0;
	encoding = FFORMAT_NONE;
	id = BIT_NONE;
}

ISO8583FieldDef::~ISO8583FieldDef() {
}

ISO8583FieldEncoding ISO8583FieldDef::getEncoding() {
	return encoding;
}

void ISO8583FieldDef::setEncoding(ISO8583FieldEncoding encoding) {
	this->encoding = encoding;
}

size_t ISO8583FieldDef::getLen() {
	return len;
}

void ISO8583FieldDef::setLen(size_t len) {
	this->len = len;
}

ISO8583Bits ISO8583FieldDef::getID() {
	return this->id;
}
