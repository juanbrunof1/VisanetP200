#ifndef SRC_TASKS_INITCOMM_H_INCLUDED
#define SRC_TASKS_INITCOMM_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskInitComm : public core::Task {
	public:
		TaskInitComm() : core::Task("InitComm") {};
		~TaskInitComm();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
