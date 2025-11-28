#pragma once

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskReadRawMagCard : public core::Task {
	public:
		TaskReadRawMagCard() : core::Task("ReadRawMagCard") {};
		~TaskReadRawMagCard();
		TASK_RESULT execute(core::Context *context);
	private:
		core::Context* context;
		TASK_RESULT getMSRData();

};
