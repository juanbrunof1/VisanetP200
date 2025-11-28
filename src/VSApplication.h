/*
 * VSApplication.h
 *
 *  Created on: 30/5/2017
 *      Author: RaudiS1
 */

#ifndef SRC_VSAPPLICATION_H_
#define SRC_VSAPPLICATION_H_
#include <Application/Application.h>
#include "Thread/Runnable.h"
#include "UI/IdleVideoView.h"

/**
 *  @brief VSApplication
 *
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  20-06-2017
 */


class VSApplication : public core::Application, public Runnable {
public:

	static VSApplication *instance() {
			if (!s_instance)
				s_instance = new VSApplication;
			return s_instance;
	}


	VSApplication(std::string appName = "");
	virtual ~VSApplication();
	void start();
	void waitForEvents();
	int resultByEvents();
	int getEntryMode();
	bool isCommandProcessed();
	void setTransactionData(void* td);
	void* getTransactionData();
	APP_RESULT executeWorkflow(core::Workflow *wf);
	void setBeepVolume(int volume);
	int getBeepVolume();
	void setName(std::string name);

	//functions to handle command DPS behavior.
	bool goToHomeDSP();
	//------


	//jbf 20200618 ------------------------------------------
	//void setTimeReboot(int timeRb);
	//int getTimeReboot();
	/*
	void setLocalTimeReboot(int timeRb);
	int getLocalTimeReboot();
	*/
	
	void setLocalTimeR(std::string s1);
	std::string getLocalTimeR();
	//jbf ---------------------------------------------------



private:
	static VSApplication *s_instance;
	IdleVideoView view;
	int result;
};

#endif /* SRC_VSAPPLICATION_H_ */
