// precompiled header
#include <Application/Task.h>
#include <UI/WaitView.h>
#include <log/liblog.h>
#include <sstream>
#include <cstdlib>
#include <cmath>
// related header --------------------------------------------------------------------------------------
#include "TaskAddItemPurchase.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

#include "../TransactionData.h"
#include "../UI/PurchaseView.h"
#include "../Utils/Converter.h"
#include "../Utils/String.h"
#include "../Thread/Thread.h"
#include <sys/time.h>




TaskAddItemPurchase::TaskAddItemPurchase() : core::Task("AddItemPurchase"){
}

TaskAddItemPurchase::~TaskAddItemPurchase() {
}

TaskAddItemPurchase::TASK_RESULT TaskAddItemPurchase::execute(core::Context* context) {

		int res;
		PurchaseView view;
		TransactionData* td = static_cast<TransactionData*>(context->transactionData);

		int recCount=0;
		TASK_RESULT result= EXIT;


		// Added by Bruno Fuentes 23NOV19
		std::string currCode = td->getTextVar("CMD_PrompMessage13").c_str();
		if (currCode.length() <= 0) {			
			// Load Currency Symbol from DataBase
			view.setCurrencySymbol(td->getTextVar("CFO_REQUEST_P2"));			
		}
		else
		{
			// Load Currency Symbol from DataBase
			view.setCurrencySymbol(td->getTextVar("CMD_PrompMessage13").c_str());						
		}	
		// Added by Bruno Fuentes 23NOV19
		LOGF_TRACE("Line %d, ***DATO SIMBOLO MONEDA: %s**********************", __LINE__, currCode.c_str());	

		view.setHeaderTitle("VENTA");
		view.setBodyTitle("ORDEN DE COMPRA");

		// Copy all data in TD for Item
		unsigned short count, size = td->purchaseItemSize();
		std::string name, id, data, descripcion;
		char signo;
		bool status;
		long double total ,price;


			for(unsigned int i = 0; i < size; i++){
				data = td->getPurchaseItem(i);
				status = parserItemData(data,id,name,descripcion,signo,price,total);
				if (status) {
					view.addItem(id, name, descripcion, signo, std::abs(price));
					view.updateTotal(total);
					td->setTextVar("ITE_RESPONSE",Converter::DecimalToHex(Converter::HexToBit("00").to_ulong()));
				} else {
					td->removeLastPurchaseItem();
					td->setTextVar("ITE_RESPONSE",Converter::DecimalToHex(Converter::HexToBit("01").to_ulong()));
				}
			}

		if(status){
			view.showAsync();
		}



		return SUCCESS;
}

bool TaskAddItemPurchase::parserItemData(std::string data, std::string &id, std::string& name, std::string &descripcion, char &signo, long double& price, long double& total){

	bool goodFormat = true;

	std::size_t lengthId,lengthName,lengthDescripcion,lengthSigno,lengthPrice,lengthTotal; //, nextIndex, currentIndex = data.find('|', 0);

	std::vector<std::string> parseData;

	parseData = String::split(data, '|');

	if 	(parseData.size() == 6) {
		id = std::string(1,parseData[0][1]);
		name = parseData[1];
		descripcion = parseData[2];
		signo = parseData[3][0];
		price = parseData[4].empty()?0:Converter::StrToLongInt(parseData[4].c_str());
		total = Converter::StrToLongInt(parseData[5].c_str());

		lengthId = parseData[0].size();
		lengthName = name.size();
		lengthDescripcion = descripcion.size();
		lengthSigno = parseData[3].size();
		lengthPrice = parseData[4].size();
		lengthTotal = parseData[5].size();

		if (data.length() > 72  ||
			lengthId != 2 ||
			lengthName == 0 ||
			lengthSigno != 1 ||
			lengthTotal == 0 ||
			lengthName > 20 ||
			lengthPrice > 12 ||
			lengthTotal > 12) {
			goodFormat = false;
		}
	}
	else { //mensaje mal formado.
		goodFormat = false;
	}

	return goodFormat;
}
