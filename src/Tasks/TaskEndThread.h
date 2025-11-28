#ifndef SRC_TASKS_ENDTHREAD_H_INCLUDED
#define SRC_TASKS_ENDTHREAD_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskEndThread : public core::Task {
	public:
		TaskEndThread() : core::Task("EndThread") {};
		~TaskEndThread();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
