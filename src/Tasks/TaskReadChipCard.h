#ifndef SRC_TASKS_READCHIPCARD_H_INCLUDED
#define SRC_TASKS_READCHIPCARD_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskReadChipCard : public core::Task {
	public:
		TaskReadChipCard() : core::Task("ReadChipCard") {};
		~TaskReadChipCard();
		TASK_RESULT execute(core::Context *context);
	private:
		core::Context *context;

};
#endif
