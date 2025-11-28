#ifndef SRC_WORKFLOWMANAGER_H_
#define SRC_WORKFLOWMANAGER_H_
#include "VSApplication.h"
#include "Thread/Runnable.h"
#include "WorkflowFactory.h"
#include "Comm/ECRMessage.h"

/**
 *  @brief WorkFlowManager
 *  @note  Class To Handle The WorkFlow Process Thread
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  20-06-2017
 */

class WorkFlowManager : public Runnable{
public:

	WorkFlowManager();
	virtual ~WorkFlowManager();
	void start();
private:
	int result;
	WorkflowFactory wff;
	core::Workflow* workflow;
	bool firstRun;
	bool gotoHome;
	bool gotoItems;
	bool gotoBines;
	int lastResult;

	ECRMessage* processIncomingCMD(bool *reconnect);
	int processOutcomingCMD();
};

#endif /* SRC_WORKFLOWMANAGER_H_ */
