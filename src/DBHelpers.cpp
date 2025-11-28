// precompiled header
#include "pch.h"
// related header --------------------------------------------------------------------------------------
#include "DBHelpers.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

namespace dbHelpers {

/**
 * @brief Returns the Trx Sequence Number (EMV), increments and updates it in the DB.
 * @param db
 * @return
 */
std::string getTrxSequenceNumber(core::Database* db) {
	unsigned int seqNbr=1;
	core::Table *table=NULL;
	char strSQL[100];
	char temp[8];

	if(db->executeSQL("select trxSeqNbr from TERMINAL;", &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	seqNbr = atoi(table->getCurrentRow()->getFieldValue("trxSeqNbr").c_str());

	if(seqNbr>=999999) seqNbr=1;
	else seqNbr++;

	sprintf(strSQL, "update TERMINAL set trxSeqNbr = %d;", seqNbr);
	db->executeSQL(strSQL);

End:
	if(table) delete table;

	sprintf(temp, "%d", seqNbr);

	return temp;
}


void incrementTraceNumber(core::Database* db, unsigned int recID) {
	unsigned int traceNumber;
	unsigned int maxTraceNumber;
	core::Table *table=NULL;
	char strSQL[100];

	sprintf(strSQL, "select traceNumber, maxTraceNumber from ISO8583 where recId=%d;", recID);

	if(db->executeSQL(strSQL, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	traceNumber = atoi(table->getCurrentRow()->getFieldValue("traceNumber").c_str());
	maxTraceNumber = atoi(table->getCurrentRow()->getFieldValue("maxTraceNumber").c_str());

	if(traceNumber>=maxTraceNumber) traceNumber=1;
	else traceNumber++;
	sprintf(strSQL, "update ISO8583 set traceNumber = %d where recId=%d;", traceNumber, recID);
	db->executeSQL(strSQL);

End:
	if(table) delete table;
}


void incrementBatchNumber(core::Database* db, unsigned int recID) {
	unsigned int batchNumber;
	unsigned int maxBatchNumber;
	core::Table *table=NULL;
	char strSQL[100];

	sprintf(strSQL, "select batchNumber, maxBatchNumber from BATCHDESCRIPTORS where recId=%d;", recID);

	if(db->executeSQL(strSQL, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	batchNumber = atoi(table->getCurrentRow()->getFieldValue("batchNumber").c_str());
	maxBatchNumber = atoi(table->getCurrentRow()->getFieldValue("maxBatchNumber").c_str());

	if(batchNumber>=maxBatchNumber) batchNumber=1;
	else batchNumber++;
	sprintf(strSQL, "update BATCHDESCRIPTORS set batchNumber = %d where recId=%d;", batchNumber, recID);
	db->executeSQL(strSQL);

End:
	if(table) delete table;
}

void incrementReceiptNumber(core::Database* db, unsigned int recID) {
	unsigned int receiptNumber;
	unsigned int maxReceiptNumber;
	core::Table *table=NULL;
	char strSQL[100];


	sprintf(strSQL, "select receiptNumber, maxReceiptNumber from BATCHDESCRIPTORS where recId=%d;", recID);

	if(db->executeSQL(strSQL, &table)!=core::Database::SUCCESS) goto End;
	if(table->moveNext()!=core::Table::SUCCESS) goto End;

	receiptNumber = atoi(table->getCurrentRow()->getFieldValue("receiptNumber").c_str());
	maxReceiptNumber = atoi(table->getCurrentRow()->getFieldValue("maxReceiptNumber").c_str());

	if(receiptNumber>=maxReceiptNumber) receiptNumber=1;
	else receiptNumber=+1;
	sprintf(strSQL, "update BATCHDESCRIPTORS set receiptNumber = %d where recId=%d;", receiptNumber, recID);
	db->executeSQL(strSQL);

End:
	if(table) delete table;
}


bool isDemoMode(core::Database* db) {
	core::Table *table=NULL;
	bool demoMode;

	if(db->executeSQL("select demoMode from TERMINAL", &table)!=core::Database::SUCCESS) return false;

	if(table->moveNext()!=core::Table::SUCCESS) {
		delete table;
		return false;
	}

	demoMode = atoi(table->getCurrentRow()->getFieldValue("demoMode").c_str());

	delete table;
	return demoMode;
}

bool isPrintEnabled(core::Database* db) {
	core::Table *table=NULL;
	bool demoMode;

	if(db->executeSQL("select printEnabled from TERMINAL", &table)!=core::Database::SUCCESS) return false;

	if(table->moveNext()!=core::Table::SUCCESS) {
		delete table;
		return false;
	}

	demoMode = atoi(table->getCurrentRow()->getFieldValue("printEnabled").c_str());

	delete table;
	return demoMode;
}

}
