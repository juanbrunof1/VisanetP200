#ifndef SRC_MSGS_CUSTOMISO8583MESSAGE_H_INCLUDED
#define SRC_MSGS_CUSTOMISO8583MESSAGE_H_INCLUDED

// precompiled header
#include "../pch.h"

class CustomISO8583Message: public core::ISO8583Message {
public:
	CustomISO8583Message();
	virtual ~CustomISO8583Message();
};

#endif
