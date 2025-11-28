#pragma once

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskPresentRawCard : public core::Task {
	public:
		TaskPresentRawCard() : core::Task("PresentRawCard") {};
		~TaskPresentRawCard();
		TASK_RESULT execute(core::Context *context);
	private:
		core::Context *context;
		int uiResult;
		TASK_RESULT startTecSelection(int mask);
		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata);

};

