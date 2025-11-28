#ifndef SRC_TASKS_READMAGCARD_H_INCLUDED
#define SRC_TASKS_READMAGCARD_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskReadMagCard : public core::Task {
	public:
		TaskReadMagCard() : core::Task("ReadMagCard") {};
		~TaskReadMagCard();
		TASK_RESULT execute(core::Context *context);
	private:
		core::Context* context;
		TASK_RESULT getMSRData();

};
#endif
