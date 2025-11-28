/*
 * CustomVFA.h
 *
 *  Created on: 5/1/2017
 *      Author: GabrielaT1
 */

#ifndef SRC_VFA_CUSTOMVFA_H_INCLUDED
#define SRC_VFA_CUSTOMVFA_H_INCLUDED

// precompiled header
#include "../pch.h"

class CustomVFA {
public:
	CustomVFA();
	virtual ~CustomVFA();

	typedef enum  	{	SUCCESS=0,
						FAILURE=1}  VFA_RESULT;

	virtual VFA_RESULT formatMsg(void* transactionData)=0;
	virtual VFA_RESULT parseMsg(void* transactionData)=0;

};

#endif

