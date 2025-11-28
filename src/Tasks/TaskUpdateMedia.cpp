// precompiled header
#include "../pch.h"
// related header --------------------------------------------------------------------------------------
#include "TaskUpdateMedia.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "../TransactionData.h"
#include "../Utils/OpenDir.h"
#include "TaskCheckPassword.h"
#include <UI/AlertView.h>
#include <UI/WaitView.h>

TaskUpdateMedia::~TaskUpdateMedia() {}

TaskUpdateMedia::TASK_RESULT TaskUpdateMedia::execute(core::Context *context) {
	TransactionData* td = static_cast<TransactionData*>(context->transactionData);
	std::list<std::string> imageList;
	TaskCheckPassword taskCheckPass;
	TASK_RESULT result;
	core::AlertView alertView;
	core::WaitView waitView;

	//OpenDir::read_directory("/home/usr1/www/240x320C21N/Slider",".png", this->imageList);

	if(!OpenDir::fileExists("/mnt/usbstor1/idle.gif"))
		{
		LOGF_TRACE("idle.gif not found");
		return SUCCESS;
		}

	result = taskCheckPass.execute(context);
	if(result!=SUCCESS) return result;

	waitView.setHeaderTitle(context->getCurrentWorkflowName());
	waitView.setBodyTitle("Copiando archivo de medios...");
	waitView.show();



	//if(!OpenDir::copy_file("/mnt/usbstor1/idle.gif", "/home/usr1/www/800x480C13T/Slider/idle.gif"))
	if(!OpenDir::copy_file("/mnt/usbstor1/idle.gif", "/home/usr1/flash/Slider/idle.gif"))
		{
		core::Error::setDescription("Error copiando archivo de medios");
		return FAILURE;
		}

	OpenDir::copy_file("/home/usr1/flash/Slider/idle.gif", "/home/usr1/flash/Slider/idle1.gif");

	alertView.setHeaderTitle(context->getCurrentWorkflowName());
	alertView.setBodyTitle("Archivo copiado. Puede remover la memoria USB ahora.");
	alertView.setInputTimeOut(3);
	alertView.show(core::AlertView::TYPE_INFO);

	return SUCCESS;
}
