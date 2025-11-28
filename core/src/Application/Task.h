#ifndef CORE_APPLICATION_TASK_H_INCLUDED
#define CORE_APPLICATION_TASK_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "Context.h"

namespace core {

class Task {
	public:
		typedef enum  {	SUCCESS = 0,
			 	 	 	EXIT = 1,
			 	 	 	CANCEL = -1,
			 	 	 	TIMEOUT = -2,
			 	 	 	FAILURE = -3,
						EXIT_DELBIN = -4,
						ADD_BIN = -5
						}  TASK_RESULT;

		Task();
		virtual ~Task();
		Task(std::string name, std::string jumpToTask);
		Task(std::string name);
		std::string getName() const;

		virtual TASK_RESULT execute(Context *context)=0;
		void setJumpToTask(std::string taskName);
		std::string getJumpToTask();

		TASK_RESULT addSubTask(Task *subtask);
		Task* getFirstSubtask();
		Task* getNextSubtask();


	private:
		std::string name;

		std::vector<Task*> subtasks;
		unsigned int currSubtaskIdx;

	protected:
		std::string jumpToTask;

};

}

#endif
