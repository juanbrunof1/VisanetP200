#ifndef SRC_MSGS_MSGVOID_H_INCLUDED
#define SRC_MSGS_MSGVOID_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <Application/Context.h>
#include "CustomISO8583Message.h"


class MsgVoid : public CustomISO8583Message {
	public:
		ISO8583_RESULT load(void* transactionData);
		ISO8583_RESULT unload(void* transactionData);
	private:
};
#endif
