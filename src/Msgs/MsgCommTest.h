#ifndef SRC_MSGS_MSGCOMMTEST_H_INCLUDED
#define SRC_MSGS_MSGCOMMTEST_H_INCLUDED


// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
//#include <Application/Context.h>
#include "CustomISO8583Message.h"


class MsgCommTest : public CustomISO8583Message {
	public:
		ISO8583_RESULT load(core::Context *context);
		ISO8583_RESULT unload(core::Context *context);
	private:

};
#endif
