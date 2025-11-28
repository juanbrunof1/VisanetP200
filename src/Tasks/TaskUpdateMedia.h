#ifndef SRC_TASKS_UpdateMedia_H_INCLUDED
#define SRC_TASKS_UpdateMedia_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskUpdateMedia : public core::Task {
	public:
		TaskUpdateMedia() : core::Task("UpdateMedia") {};
		~TaskUpdateMedia();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
