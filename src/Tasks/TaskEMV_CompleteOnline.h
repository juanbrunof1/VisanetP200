#ifndef SRC_TASKS_EMV_CompleteOnline_H_INCLUDED
#define SRC_TASKS_EMV_CompleteOnline_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskEMV_CompleteOnline : public core::Task {
	public:
		TaskEMV_CompleteOnline() : core::Task("EMV_CompleteOnline") {};
		~TaskEMV_CompleteOnline();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
