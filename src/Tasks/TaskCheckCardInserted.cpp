// precompiled header
#include <Application/Task.h>
#include <Application/Error.h>
#include <log/liblog.h>
#include <sstream>
#include <cstdlib>
#include <cmath>
// related header --------------------------------------------------------------------------------------
#include "TaskCheckCardInserted.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../UI/AlertViewTimeOut.h"

TaskCheckCardInserted::TaskCheckCardInserted() : core::Task("TaskCheckCardInserted"){
}

TaskCheckCardInserted::~TaskCheckCardInserted() {
}

TaskCheckCardInserted::TASK_RESULT TaskCheckCardInserted::execute(core::Context* context) {
		TransactionData* td = static_cast<TransactionData*>(context->transactionData);
		TASK_RESULT result= SUCCESS;

		if(td->entryMode == td->ENTRY_MODE_CHIP && !context->getEmvManager()->isCardInserted()){
			context->getEmvManager()->stopTransaction();
			context->getDictionary()->setToken("core_task_failed","TARJETA RETIRADA ANTES DE TIEMPO");

			//OPERACION FALLIDA
			/*AlertViewTimeOut alertView;
			alertView.setHeaderTitle("VISANET");
			alertView.setBodyTitle("TARJETA RETIRADA ANTES DE TIEMPO");
			alertView.setHideButtons();
			alertView.setTimeOut(1);
			alertView.show(AlertViewTimeOut::TYPE_ERROR);*/
			td->setIntVar("codeStatus", 0x02);
			result = FAILURE;
		}

		return result;
}
