#ifndef SRC_TASKS_ENDTRANSACTION_H_INCLUDED
#define SRC_TASKS_ENDTRANSACTION_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskEndTransaction : public core::Task {
	public:
		TaskEndTransaction() : core::Task("EndTransaction") {};
		~TaskEndTransaction();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
