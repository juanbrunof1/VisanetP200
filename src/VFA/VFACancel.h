/*
 * VFACancel.h
 *
 *  Created on: 24/1/2017
 *      Author: GabrielaT1
 */

#ifndef SRC_VFA_VFACANCEL_H_INCLUDED
#define SRC_VFA_VFACANCEL_H_INCLUDED

// precompiled header
#include "../pch.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
//#include <Application/Context.h>
#include "CustomVFA.h"


class VFACancel : public CustomVFA {
	public:
		VFA_RESULT formatMsg(void* transactionData);
		VFA_RESULT parseMsg(void* transactionData);
	private:
};

#endif /* SRC_VFA_VFACANCEL_H_ */
