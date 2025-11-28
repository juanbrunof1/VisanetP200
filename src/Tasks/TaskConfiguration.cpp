// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskConfiguration.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../DBHelpers.h"
#include "../TransactionData.h"
#include "../UI/TestView.h"

#include "../Comm/ECR.h"
#include "../Utils/Converter.h"
#include "../Thread/Thread.h"
#include "../versionApp.h"
#include "../UI/AlertViewTimeOut.h"

TaskConfiguration::~TaskConfiguration() {}

TaskConfiguration::TASK_RESULT TaskConfiguration::execute(core::Context *context) {
	TASK_RESULT result=EXIT;
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);


	std::stringstream sqlQuery;
	core::Table *table = NULL;
	int error=0;

	if (td->commandType == CMD_CONFIG) {
		AlertViewTimeOut alertView;

		alertView.setHeaderTitle(getVersionApp());
		alertView.setHideButtons();
		alertView.setTimeOut(1);

		sqlQuery << "update configOptions set CFO_P1='"<<td->getTextVar("CFO_REQUEST_P1").c_str()
					<< "', CFO_P2='" <<td->getTextVar("CFO_REQUEST_P2").c_str()
					<< "', CFO_P3='" <<td->getTextVar("CFO_REQUEST_P3").c_str()
					<< "', CFO_P4='" <<td->getTextVar("CFO_REQUEST_P4").c_str()
					<< "', CFO_P5='" <<td->getTextVar("CFO_REQUEST_P5").c_str()
					<< "', CFO_P6='" <<td->getTextVar("CFO_REQUEST_P6").c_str()
					<< "', CFO_P7='" <<td->getTextVar("CFO_REQUEST_P7").c_str()
					<< "', CFO_P8='" <<td->getTextVar("CFO_REQUEST_P8").c_str()
					<< "', CFO_P9='" <<td->getTextVar("CFO_REQUEST_P9").c_str()
					<< "', CFO_P10='"<<td->getTextVar("CFO_REQUEST_P10").c_str()
					<< "', CFO_P11='"<<td->getTextVar("CFO_REQUEST_P11").c_str()
					<< "', CFO_P12='"<<td->getTextVar("CFO_REQUEST_P12").c_str()
					<< "', CFO_P13='"<<td->getTextVar("CFO_REQUEST_P13").c_str()
					<< "', CFO_P14='"<<td->getTextVar("CFO_REQUEST_P14").c_str()
					<< "', CFO_P15='"<<td->getTextVar("CFO_REQUEST_P15").c_str()
					<< "', CFO_P16='"<<td->getTextVar("CFO_REQUEST_P16").c_str()
					<< "', CFO_P17='"<<td->getTextVar("CFO_REQUEST_P17").c_str()
					<< "'";

		if (context->getParamsDB()->executeSQL(sqlQuery.str()) != core::Database::SUCCESS)
			error = 1;

		td->setTextVar("CFO_RESPONSE_P2",
						core::utils::getTerminalSerialNumber().c_str());
		td->setTextVar("CFO_RESPONSE_P3",
						"MX     ");

		if (error==0) {
			 alertView.setBodyTitle("CONFIGURACION GRABADA EXITOSAMENTE." );
			 td->setTextVar("CFO_RESPONSE_P1", Converter::DecimalToHex(Converter::HexToBit("00").to_ulong())); //00 Configuracion grabada exitosamente;
			 alertView.show(AlertViewTimeOut::TYPE_OK);
		} else {
			alertView.setBodyTitle("ERROR AL GRABAR LA CONFIGURACION.");
			td->setTextVar("CFO_RESPONSE_P1", Converter::DecimalToHex(Converter::HexToBit("02").to_ulong()));//02 Error al grabar configuración
			alertView.show(AlertViewTimeOut::TYPE_ERROR);
		}
	}

	return result;
}
