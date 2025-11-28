#ifndef SRC_WORKFLOWFACTORY_H_INCLUDED
#define SRC_WORKFLOWFACTORY_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "WorkflowIDs.h"

class WorkflowFactory {
	public:
		WorkflowFactory();
		~WorkflowFactory();
		typedef enum  {SUCCESS=0, FAILURE=1}  WORKFLOW_FACTORY_RESULT;
		core::Workflow *createWorkflow(WorkFlowIDs::type wfID, std::string wfName);

	private:
		WORKFLOW_FACTORY_RESULT createWfBoot(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfTrxStartUp(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfCard(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfCardProcess(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfConfiguration(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfHome(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfCardRequest(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfCardRemove(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfSignature(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfDSP(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfCardRawRequest(core::Workflow* wf);

		/**
		    @brief Common flow for online transaction status.
		    @param wf The workflow pointer value.
		    @return Operation result.
		    @author RaudiS1@verifone.com
		    @date 23/06/2017
		*/
		WORKFLOW_FACTORY_RESULT createWfTransactionStatus(core::Workflow* wf);
		/**
		    @brief Common flow for load current purchase item list.
		    @param wf The workflow pointer value.
		    @return Operation result.
		    @author RaudiS1@verifone.com
		    @date 03/07/2017
		*/
		WORKFLOW_FACTORY_RESULT createWfPurchaseItem(core::Workflow* wf);
		/**
			@brief Common flow for inject master key
			@param wf The workflow pointer value.
			@return Operation result.
			@author RaudiS1@verifone.com
			@date 17/07/2017
		*/
		WORKFLOW_FACTORY_RESULT createWfInjectMasterKey(core::Workflow* wf);
		/**
			@brief Common flow for edit config options
			@param wf The workflow pointer value.
			@return Operation result.
			@author RaudiS1@verifone.com
			@date 13/10/2017
		*/
		WORKFLOW_FACTORY_RESULT createWfEditConfig(core::Workflow* wf);
		WORKFLOW_FACTORY_RESULT createWfEditBines(core::Workflow* wf);

};
#endif
