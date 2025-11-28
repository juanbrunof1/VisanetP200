#ifndef CORE_APPLICATION_WORKFLOW_H_INCLUDED
#define CORE_APPLICATION_WORKFLOW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <map>
#include <string>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "Context.h"
#include "Task.h"


namespace core {

class Workflow {
	public:
		typedef enum  {SUCCESS=0, FAILURE=1}  WORKFLOW_RESULT;
		Workflow();
		~Workflow();
		void setID(int id);
		int getID();
		void setName(std::string name);
		std::string getName() const;
		Task* addTask(Task *t);
		Task* addOnAbortTask(Task *t);
		//WORKFLOW_RESULT execute();

		Task* getFirstTask();
		Task* getNextTask();
		Task* getTaskByName(std::string taskName);


		Task* getFirstOnAbortTask();
		Task* getNextOnAbortTask();

		void setTransientData(void *td);
		void* getTransientData();

		void setShowCompletionMsg(bool show);
		bool getShowCompletionMsg();


	private:
		std::string name;
		int id;

		bool showCompletionMsg;
		std::vector<Task*> tasks;			// Need to store pointers because maps only store base objects thus polymorphism is not supported
		std::vector<Task*> onAbortTasks;
		unsigned int currTaskIdx;

		Context *context;

};

}

#endif
