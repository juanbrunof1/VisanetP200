// precompiled header
#include "../pch.h"

#include "CustomISO8583Message.h"

using namespace core;

CustomISO8583Message::CustomISO8583Message() {
	this->setFieldDef( B49_CURR, ISO8583FieldDef(B49_CURR, FIXED_BCD, 3));
}

CustomISO8583Message::~CustomISO8583Message() {
}

