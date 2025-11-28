#ifndef CORE_IPC_SERVER_H_INCLUDED
#define CORE_IPC_SERVER_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <ipc/ipc.h>
// project headers -------------------------------------------------------------------------------------

namespace core {



class IPCServer {
	public:
		typedef enum  {SUCCESS=0, FAILURE=1, TIMEOUT=2}  IPC_SERVER_RESULT;

		virtual ~IPCServer();
		IPCServer();

		IPC_SERVER_RESULT initialize(std::string pipeName);
		IPC_SERVER_RESULT accept();
		bool isConnected();
		IPC_SERVER_RESULT receive(void* buffer, size_t maxSize, unsigned long tout, size_t* readCount);
		IPC_SERVER_RESULT send(void* buffer, size_t size);
		IPC_SERVER_RESULT close();
		IPC_SERVER_RESULT flush();


	private:
		static void ipc_callback(void *data, vfiipc::IPC *ipc);

		vfiipc::Pipe* pipe;
		std::string pipeName;
		vfiipc::IPC* ipcObj;


};

}

#endif
