#ifndef SRC_TASKS_EMVCTLSCONTINUEOFFLINE_H_INCLUDED
#define SRC_TASKS_EMVCTLSCONTINUEOFFLINE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskEMVCtls_ContinueOffline : public core::Task {
	public:
		TaskEMVCtls_ContinueOffline() : core::Task("EMVCtls_ContinueOffline") {};
		~TaskEMVCtls_ContinueOffline();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
