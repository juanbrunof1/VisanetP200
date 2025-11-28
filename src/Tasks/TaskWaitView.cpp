/*
 * TaskWaitView.cpp
 *
 *  Created on: 28/8/2017
 *      Author: ArielG3
 */

// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskWaitView.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../Utils/Converter.h"
#include <UI/WaitView.h>

TaskWaitView::~TaskWaitView() { }

TaskWaitView::TASK_RESULT TaskWaitView::execute(core::Context *context) {

	core::WaitView _view;
	_view.setHeaderTitle("VISANET");
	_view.setBodyTitle("PROCESANDO...");
	_view.show();

	return SUCCESS;
}

