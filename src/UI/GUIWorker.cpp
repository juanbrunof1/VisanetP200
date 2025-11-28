/*
 * GUIWorker.cpp
 *
 *  Created on: 3 may. 2018
 *      Author: RaudiS1
 */

#include "GUIWorker.h"
#include <html/gui.h>
#include <log/liblog.h>

using namespace vfigui;

GUIWorker* GUIWorker::s_instance = 0;

GUIWorker::GUIWorker() {
	this->uiRequestId = 0;

}

GUIWorker* GUIWorker::instance() {
	if (!s_instance)
		s_instance = new GUIWorker;
	return (s_instance);
}

void GUIWorker::cancel(){
	if (uiRequestId > 0){
		uiInvokeCancel(uiRequestId);
		LOGF_TRACE("ABORT UI 	>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> %d",uiRequestId);
	}
    uiRequestId = 0;
}

void GUIWorker::setLastRequestId(int uiRequestId){
	this->uiRequestId = uiRequestId;
}


