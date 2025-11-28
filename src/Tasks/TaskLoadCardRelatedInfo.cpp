// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskLoadCardRelatedInfo.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"


TaskLoadCardRelatedInfo::~TaskLoadCardRelatedInfo() {}

TaskLoadCardRelatedInfo::TASK_RESULT TaskLoadCardRelatedInfo::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	char sqlQuery[1000];
	char BIN[6+1];
	core::Table* table=NULL;
	TASK_RESULT result=FAILURE;

	sprintf( sqlQuery,"SELECT T.recID as recid, type, FK_Issuers, name as issuername, binlo, binhi,(binhi18-binlo18) AS diff FROM "
						 "("
							"SELECT recID, "
							 "substr( '%s' || '000000000000000000',1,18) AS pan18, binlo,binhi,"
						 	 "SUBSTR( binlo || '000000000000000000',1,18) AS binlo18,"
						 	 "SUBSTR( binhi || '999999999999999999',1,18) AS binhi18,"
						 	 "type, FK_Issuers FROM cardranges "
			 	 	 	 	 "where length('%s')>=panMinLen and length('%s')<=panMaxLen "
						 ") T inner join issuers on fk_issuers = issuers.recID "
					  "WHERE pan18 BETWEEN binlo18 AND binhi18 ORDER BY diff ASC LIMIT 1", td->card_pan, td->card_pan, td->card_pan);

	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) {
		core::Error::setDescription("CARD NOT SUPPORTED");
		goto End;
	}

	td->cardType = (TransactionData::CARD_TYPE) atoi(table->getCurrentRow()->getFieldValue("type").c_str());
	td->recID_CardRanges = atoi(table->getCurrentRow()->getFieldValue("recID").c_str());
	td->recID_Issuers = atoi(table->getCurrentRow()->getFieldValue("FK_Issuers").c_str());

	delete table;
	table = NULL;

	// Get related records from DB ----------------------------------------------------------

	sprintf(sqlQuery, "select ISSUERS.name as IssuerName, ISSUERS.*, ISSUERSGROUPS.*, ACQUIRERS.*, BATCHDESCRIPTORS.receiptNumber \
					   from ISSUERS \
					   inner join ISSUERSGROUPS on ISSUERS.FK_issuersgroups = ISSUERSGROUPS.recID \
					   inner join ACQUIRERS on ISSUERSGROUPS.FK_Acquirers = ACQUIRERS.recID \
					   inner join COMMS on ACQUIRERS.FK_Comms = COMMS.recID \
					   inner join BATCHDESCRIPTORS on ACQUIRERS.FK_BatchDescriptors = BATCHDESCRIPTORS.recID \
					   where issuers.recID = %d", td->recID_Issuers);


	if(context->getParamsDB()->executeSQL(sqlQuery, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) {
		goto End;
	}

	td->recID_IssuersGroups = atoi(table->getCurrentRow()->getFieldValue("FK_IssuersGroups").c_str());
	td->recID_Acquirers = atoi(table->getCurrentRow()->getFieldValue("FK_Acquirers").c_str());
	td->recID_Comms = atoi(table->getCurrentRow()->getFieldValue("FK_Comms").c_str());
	td->recID_ISO8583 = atoi(table->getCurrentRow()->getFieldValue("FK_ISO8583").c_str());
	td->recID_BatchDescriptors = atoi(table->getCurrentRow()->getFieldValue("FK_BatchDescriptors").c_str());
	td->setTextVar("IssuerName", table->getCurrentRow()->getFieldValue("IssuerName").c_str());


	if(core::utils::iEquals("amex", table->getCurrentRow()->getFieldValue("IssuerName"))) td->isAmex = true;
	LOGF_TRACE("ISAMEX = %d", td->isAmex);


	result=SUCCESS;

End:
	delete table;
	return result;

}
