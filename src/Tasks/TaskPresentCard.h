#ifndef SRC_TASKS_PRESENTCARD_H_INCLUDED
#define SRC_TASKS_PRESENTCARD_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

class TaskPresentCard : public core::Task {
	public:
		TaskPresentCard() : core::Task("PresentCard") {};
		~TaskPresentCard();
		TASK_RESULT execute(core::Context *context);
	private:
		core::Context *context;
		int uiResult;
		TASK_RESULT startTecSelection(int mask);
		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata);

};
#endif
