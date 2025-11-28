#ifndef SRC_TASKS_INJECTMASTERKEY_H_INCLUDED
#define SRC_TASKS_INJECTMASTERKEY_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

/**
 *  @brief Class task for inject master key
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  17-07-2017
 */

class TaskInjectMasterKey : public core::Task {
	public:
	TaskInjectMasterKey() : core::Task("InjectMasterKey") {};
		~TaskInjectMasterKey();
		TASK_RESULT execute(core::Context *context);
	private:
};
#endif
