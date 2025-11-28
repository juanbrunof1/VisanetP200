#ifndef SRC_TASKS_INJECTTESTMK_H_INCLUDED
#define SRC_TASKS_INJECTTESTMK_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskInjectTestMK : public core::Task {
	public:
		TaskInjectTestMK() : core::Task("InjectTestMK") {};
		~TaskInjectTestMK();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
