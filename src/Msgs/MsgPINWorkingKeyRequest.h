#ifndef SRC_MSGS_PINWORKINGKEY_H_INCLUDED
#define SRC_MSGS_PINWORKINGKEY_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <ISO8583/ISO8583Message.h>

class MsgPINWorkingKeyRequest : public core::ISO8583Message {
	public:
		ISO8583_RESULT load(void* transactionData);
		ISO8583_RESULT unload(void* transactionData);
	private:

};
#endif
