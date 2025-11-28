#ifndef SRC_DBHELPERS_H_INCLUDED
#define SRC_DBHELPERS_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <Database/Database.h>

namespace dbHelpers {

std::string getTrxSequenceNumber(core::Database* db);
void incrementTraceNumber(core::Database* db, unsigned int recID);
void incrementBatchNumber(core::Database* db, unsigned int recID);
	void incrementReceiptNumber(core::Database* db, unsigned int recID);
bool isDemoMode(core::Database* db);
bool isPrintEnabled(core::Database* db);

}
#endif
