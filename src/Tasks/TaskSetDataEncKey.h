#ifndef SRC_TASKS_SETDATAENCKEY_H_INCLUDED
#define SRC_TASKS_SETDATAENCKEY_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskSetDataEncKey : public core::Task {
	public:
		TaskSetDataEncKey() : core::Task("SetDataEncKey") {};
		~TaskSetDataEncKey();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
