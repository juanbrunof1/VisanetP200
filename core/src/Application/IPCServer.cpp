// related header --------------------------------------------------------------------------------------
#include "IPCServer.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <string.h>
// other libs headers ----------------------------------------------------------------------------------
#include <evt/libevt.h>
#include <ipc/ipc.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
#include "Events.h"


using namespace core;

IPCServer::~IPCServer() {
}

IPCServer::IPCServer() {
	this->ipcObj = NULL;
	this->pipe = NULL;
}


IPCServer::IPC_SERVER_RESULT IPCServer::initialize(std::string pipeName) {
	std::string formattedPipeName = "/tmp/" + pipeName;

	this->pipe = new vfiipc::Pipe();
	if(!this->pipe) goto Err;

	if(!this->pipe->listen(formattedPipeName.c_str())) goto Err;

	this->pipeName = pipeName;

	return SUCCESS;

Err:
	if(this->pipe) {
		this->pipe->close();
		delete this->pipe;
		this->pipe = NULL;
	}
	return FAILURE;
}

IPCServer::IPC_SERVER_RESULT IPCServer::accept() {
	vfiipc::IPC* ipc;

	ipc = this->pipe->accept(50);
	if(!ipc) return FAILURE;

	this->ipcObj = ipc;
	this->ipcObj->set_callback(&this->ipc_callback);

	return SUCCESS;
}

bool IPCServer::isConnected() {
	if(this->ipcObj) return true;
	else return false;
}


IPCServer::IPC_SERVER_RESULT IPCServer::receive(void* buffer, size_t maxSize, unsigned long tout, size_t* readCount) {

	*readCount = 0;

	if(!this->isConnected()) return FAILURE;

	memset(buffer, 0, maxSize);

	*readCount = this->ipcObj->read((unsigned char*)buffer, maxSize, tout);

	if(*readCount==0) return TIMEOUT;

	return SUCCESS;

}


IPCServer::IPC_SERVER_RESULT IPCServer::send(void* buffer, size_t size) {
	if(!this->isConnected()) return FAILURE;
	if(!this->ipcObj->write(buffer, size)) return FAILURE;
	return SUCCESS;
}

IPCServer::IPC_SERVER_RESULT IPCServer::close() {

	if(this->pipe) {
		this->pipe->close();
		delete this->pipe;
		this->pipe = NULL;
	}

	if(this->ipcObj) {
		this->ipcObj->close();
		delete this->ipcObj;
		this->ipcObj = NULL;
	}

	return SUCCESS;

}

void IPCServer::ipc_callback(void *data, vfiipc::IPC *ipc) {
	Event event;
	memset(&event, 0, sizeof(Event));
	event.id = evt_make_uid(1, EVT_IPC_IN);
	evt_raise(&event);
}

IPCServer::IPC_SERVER_RESULT IPCServer::flush() {
	unsigned char buffer;

	if(!this->isConnected()) return FAILURE;

	while(!this->ipcObj->eof()) this->ipcObj->read(&buffer, 1, 100);
	return SUCCESS;
}
