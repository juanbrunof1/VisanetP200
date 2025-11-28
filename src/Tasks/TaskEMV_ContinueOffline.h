#ifndef SRC_TASKS_EMVCONTINUEOFFLINE_H_INCLUDED
#define SRC_TASKS_EMVCONTINUEOFFLINE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskEMV_ContinueOffline : public core::Task {
	public:
		TaskEMV_ContinueOffline() : core::Task("EMV_ContinueOffline") {};
		~TaskEMV_ContinueOffline();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
