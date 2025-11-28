#ifndef SRC_TASKS_GOONLINE_H_INCLUDED
#define SRC_TASKS_GOONLINE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskGoOnline_DM : public core::Task {
	public:
		TaskGoOnline_DM() : core::Task("TaskGoOnline_DM") {};
		TaskGoOnline_DM(std::string jumpToTask) : core::Task("TaskGoOnline_DM", jumpToTask) {};
		~TaskGoOnline_DM();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
