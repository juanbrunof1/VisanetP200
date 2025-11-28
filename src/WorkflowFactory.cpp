// precompiled header
#include "pch.h"
// related header --------------------------------------------------------------------------------------
#include "WorkflowFactory.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

#include "Tasks/TaskInitComm.h"
#include "Tasks/TaskSetDataEncKey.h"
#include "Tasks/TaskSetInitialData.h"
#include "Tasks/TaskGoHome.h"
#include "Tasks/TaskConfiguration.h"
#include "Tasks/TaskAskPIN.h"
#include "Tasks/TaskPresentCard.h"
#include "Tasks/TaskPresentRawCard.h"
#include "Tasks/TaskCloseEMVSession.h"
#include "Tasks/TaskReadManualCard.h"
#include "Tasks/TaskReadMagCard.h"
#include "Tasks/TaskReadRawMagCard.h"
#include "Tasks/TaskReadChipCard.h"
#include "Tasks/TaskLoadCardRelatedInfo.h"
#include "Tasks/TaskCheckLuhn.h"
#include "Tasks/TaskCheckSupportedTrx.h"
#include "Tasks/TaskAskExpDate.h"
#include "Tasks/TaskCheckExpDate.h"
#include "Tasks/TaskAskLast4.h"
#include "Tasks/TaskAskCVV2.h"
#include "Tasks/TaskEndThread.h"
#include "Tasks/TaskEMV_ContinueOffline.h"
#include "Tasks/TaskAssembleField55.h"
#include "Tasks/TaskEMVTags.h"
#include "Tasks/TaskGoOnline_DM.h"
#include "Tasks/TaskEMV_CompleteOnline.h"
#include "Tasks/TaskTransactionStatus.h"
#include "Tasks/TaskSignature.h"
#include "Tasks/TaskEMVCtls_ContinueOffline.h"
#include "Tasks/TaskAddItemPurchase.h"
#include "Tasks/TaskClearItemPurchase.h"
#include "Tasks/TaskEncData.h"
#include "Tasks/TaskInjectTestMK.h"
#include "Tasks/TaskCheckPassword.h"
#include "Tasks/TaskInjectMasterKey.h"
#include "Tasks/TaskClearAll.h"
#include "Tasks/TaskWaitView.h"
#include "Tasks/TaskCheckCardInserted.h"
#include "Tasks/TaskListEditable.h"
#include "Tasks/TaskListEditBines.h"
#include "Tasks/TaskApplyConfigExtra.h"
#include "Tasks/TaskApplyConfigBin.h"
#include "Tasks/TaskConfirmAmount.h"
#include "Tasks/TaskDisplayMessage.h"
#include "Tasks/TaskInitTimer.h"
#include "Tasks/TaskCheckTimer.h"
#include "Tasks/TaskUpdateMedia.h"
#include "Tasks/TaskBranding.h"

using namespace core;

WorkflowFactory::WorkflowFactory() {}

WorkflowFactory::~WorkflowFactory() {}

Workflow* WorkflowFactory::createWorkflow(WorkFlowIDs::type wfID, std::string wfName) {
	Workflow* wf = new Workflow();
	wf->setName(wfName);
	wf->setID(wfID);
	LOGF_TRACE(">>>>>>>>>>>>>>>>>>>>>>>>>>WORKFLOWID: %d", wfID);//EGC
	switch(wfID) {
		case WorkFlowIDs::BOOT:
			this->createWfBoot(wf);
			break;
		case WorkFlowIDs::ECR_CONFIG:
			this->createWfConfiguration(wf);
			break;
		case WorkFlowIDs::HOME:
			this->createWfHome(wf);
			break;
		case WorkFlowIDs::ECR_CARD_REQUEST:
			this->createWfCardRequest(wf);
			break;
		case WorkFlowIDs::ECR_CARD_REMOVE:
			this->createWfCardRemove(wf);
			break;
		case WorkFlowIDs::ECR_ONLINE_TRANSACTION_STATUS:
			this->createWfTransactionStatus(wf);
			break;
		case WorkFlowIDs::ECR_PURCHASE_ITEM:
			this->createWfPurchaseItem(wf);
			break;
		case WorkFlowIDs::INJECT_MASTER_KEY:
			this->createWfInjectMasterKey(wf);
			break;
		case WorkFlowIDs::ECR_SIGNATURE:
			this->createWfSignature(wf);
			break;
		case WorkFlowIDs::ECR_EDIT_CONFIG:
			this->createWfEditConfig(wf);
			break;
		case WorkFlowIDs::ECR_EDIT_BINES:
			this->createWfEditBines(wf);
			break;
		case WorkFlowIDs::ECR_DSP:
			this->createWfDSP(wf);
			break;
		case WorkFlowIDs::ECR_READ_RAW_MSR:
			this->createWfCardRawRequest(wf);
			break;
	}


	return wf;
}


/**
 * @brief Common flow for every transaction that requires a card.
 * @param wf
 * @return
 */
WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfCard(Workflow* wf) {
	Task *task;

	task = wf->addTask(new TaskPresentCard());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskReadManualCard());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskReadMagCard());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskReadChipCard());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskCheckLuhn());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskAskExpDate());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task =wf->addTask(new TaskCheckExpDate());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	return SUCCESS;
}




//#################################################################################################
// COMMON WORKFLOWS
//#################################################################################################

/**
 * @brief Common flow for transaction start up (setting trxType, trxTime, etc).
 * @param wf
 * @return
 */
WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfTrxStartUp(Workflow* wf) {
	Task *task;
	wf->addTask(new TaskSetInitialData());
	wf->addTask(new TaskApplyConfigExtra());
	return SUCCESS;
}


//#################################################################################################

/**
 *
 * @param wf
 * @return
 */
WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfBoot(Workflow* wf) {
	Task *task;
	this->createWfTrxStartUp(wf);
	wf->addTask(new TaskInjectTestMK()); //TODO: Only for development
	wf->addTask(new TaskUpdateMedia());
	//wf->addTask(new TaskSetDataEncKey());
	//wf->addTask(new TaskCheckMasterKey());
	//wf->addTask(new TaskInitComm());
	return SUCCESS;
}


/**
 *
 * @param wf
 * @return
 */
WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfConfiguration(Workflow* wf) {
	Task *task;
	wf->addTask(new TaskConfiguration());
	return SUCCESS;
}


WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfHome(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskClearAll());
	wf->addTask(new TaskClearItemPurchase());
	return SUCCESS;
}


/*WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfCardRequest(core::Workflow* wf)
{

	this->createWfCard(wf);
	wf->addTask(new TaskEMV_ContinueOffline())->addSubTask(new TaskCheckCardInserted());
	wf->addTask(new TaskEMVCtls_ContinueOffline())->addSubTask(new TaskCheckCardInserted());
	wf->addTask(new TaskAssembleField55())->addSubTask(new TaskCheckCardInserted());
	wf->addTask(new TaskEncData())->addSubTask(new TaskCheckCardInserted());

	// On Abort tasks ----------------------------------------------------------
	wf->addOnAbortTask(new TaskCheckCardInserted());

	return SUCCESS;
}*/

WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfCardRequest(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskInitTimer());
	this->createWfCard(wf);
	this->createWfCardProcess(wf);

	task = wf->addTask(new TaskConfirmAmount());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskAssembleField55());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskEncData());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	// On Abort tasks ----------------------------------------------------------
	wf->addOnAbortTask(new TaskCheckCardInserted());

	return SUCCESS;
}

WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfCardProcess(core::Workflow* wf)
{
	Task *task;

	task = wf->addTask(new TaskEMV_ContinueOffline());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskEMVCtls_ContinueOffline());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	// On Abort tasks ----------------------------------------------------------
	task = wf->addOnAbortTask(new TaskAssembleField55()); //->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskEncData());
	task->addSubTask(new TaskCheckTimer());
	//task->addSubTask(new TaskCheckCardInserted());

	return SUCCESS;
}

WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfCardRemove(core::Workflow* wf)
{
	Task *task;
	//wf->addTask(new TaskBranding()); // jbf 20201116
	wf->addTask(new TaskCloseEMVSession());
	return SUCCESS;
}


WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfTransactionStatus(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskEMV_CompleteOnline());
	wf->addTask(new TaskTransactionStatus());
	return SUCCESS;
}


WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfPurchaseItem(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskAddItemPurchase());
	return SUCCESS;
}


WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfInjectMasterKey(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskCheckPassword());
	wf->addTask(new TaskInjectMasterKey());
	return SUCCESS;
}

WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfSignature(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskSignature())->addSubTask(new TaskCheckCardInserted());
	return SUCCESS;
}


#include "Model/CFGTableModel.h"
WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfEditConfig(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskCheckPassword());
	wf->addTask((new TaskListEditable())->addModel(new CFGTableModel));
	wf->addTask(new TaskApplyConfigExtra());
	return SUCCESS;
}

#include "Model/CFGTableBinModel.h"
WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfEditBines(core::Workflow* wf)
{
	Task *task;
	wf->addTask(new TaskCheckPassword());
	wf->addTask((new TaskListEditBines())->addModel(new CFGTableBinModel));
	//wf->addTask(new TaskApplyConfigBin());
	return SUCCESS;
}

WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfDSP(core::Workflow* wf)
{
	Task *task;
	//wf->addTask(new TaskBranding()); // jbf 20201116
	wf->addTask(new TaskDisplayMessage());
	return SUCCESS;
}

WorkflowFactory::WORKFLOW_FACTORY_RESULT WorkflowFactory::createWfCardRawRequest(core::Workflow* wf) {
	Task *task;
	wf->addTask(new TaskInitTimer());
	wf->addTask(new TaskPresentRawCard());
	wf->addTask(new TaskCheckTimer());
	wf->addTask(new TaskReadRawMagCard());
//	wf->addTask(new TaskEncData());


/*
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	this->createWfCardProcess(wf);

	task = wf->addTask(new TaskConfirmAmount());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskAssembleField55());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	task = wf->addTask(new TaskEncData());
	task->addSubTask(new TaskCheckCardInserted());
	task->addSubTask(new TaskCheckTimer());

	// On Abort tasks ----------------------------------------------------------
	wf->addOnAbortTask(new TaskCheckCardInserted());
*/
	return SUCCESS;
}
