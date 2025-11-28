#ifndef SRC_VFA_VFASIGNATURE_H_INCLUDED
#define SRC_VFA_VFASIGNATURE_H_INCLUDED

// precompiled header
#include "../pch.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
//#include <Application/Context.h>
#include "CustomVFA.h"


class VFASignature : public CustomVFA {
	public:
	VFA_RESULT formatMsg(void* transactionData);
	VFA_RESULT parseMsg(void* transactionData);
	private:
};

#endif
