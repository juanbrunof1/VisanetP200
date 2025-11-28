#ifndef SRC_TASKS_LOADCARDRELATEDINFO_H_INCLUDED
#define SRC_TASKS_LOADCARDRELATEDINFO_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskLoadCardRelatedInfo : public core::Task {
	public:
		TaskLoadCardRelatedInfo() : core::Task("LoadCardRelatedInfo") {};
		~TaskLoadCardRelatedInfo();
		TASK_RESULT execute(core::Context *context);
	private:

};
#endif
