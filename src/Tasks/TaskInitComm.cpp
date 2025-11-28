// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskInitComm.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"

TaskInitComm::~TaskInitComm() {}

TaskInitComm::TASK_RESULT TaskInitComm::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	core::Table *table=NULL;
	char sqlQuery[200];
	core::WaitView view;
	TASK_RESULT result=FAILURE;


	sprintf(sqlQuery, "select NP.* from TERMINAL TE inner join NETWORKPROFILES NP on TE.FK_networkProfile = NP.recID");
	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	view.setHeaderTitle(context->getCurrentWorkflowName());
	view.setBodyTitle("INICIALIZANDO COMMS...");
	view.show();

//	context->getCommManager()->applyNetworkSettings(table->getCurrentRow()->getFieldValue("media"),
//													atoi(table->getCurrentRow()->getFieldValue("autoStart").c_str()),
//													atol(table->getCurrentRow()->getFieldValue("tout").c_str()),
//													atoi(table->getCurrentRow()->getFieldValue("dhcp").c_str()),
//													core::utils::nullToEmpty((char*)table->getCurrentRow()->getFieldValue("localIP").c_str()),
//													core::utils::nullToEmpty((char*)table->getCurrentRow()->getFieldValue("netmask").c_str()),
//													core::utils::nullToEmpty((char*)table->getCurrentRow()->getFieldValue("gateway").c_str()),
//													core::utils::nullToEmpty((char*)table->getCurrentRow()->getFieldValue("dns1").c_str()),
//													core::utils::nullToEmpty((char*)table->getCurrentRow()->getFieldValue("dns2").c_str()));

	LOGF_TRACE("CHECK NETWORK STATUS = %d", context->getCommManager()->checkNetworkStatus());
	LOGF_TRACE("LOCAL IP = %s", context->getCommManager()->getLocalIP().c_str());
	//LOGF_TRACE("ATTACH = %d", context->getCommManager()->attachNetwork(false));

	result = SUCCESS;

End:
	if(table) delete table;
	return result;



	return SUCCESS;
}
