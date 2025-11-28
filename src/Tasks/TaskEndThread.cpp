// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskEndThread.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../Thread/Thread.h"
#include <errno.h>
TaskEndThread::~TaskEndThread() {}

TaskEndThread::TASK_RESULT TaskEndThread::execute(core::Context *context) {

	if (pthread_mutex_trylock(&Thread::mutex) != 0){
		pthread_mutex_unlock(&Thread::mutex);
	}
	pthread_cond_signal( &Thread::condition_send );

	return SUCCESS;
}
