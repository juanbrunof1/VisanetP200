/*
 * IdleScreen.h
 *
 *  Created on: 19 oct. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_IDLESCREEN_H_
#define SRC_IDLESCREEN_H_
#include "Thread/Runnable.h"
#include "VSApplication.h"

class IdleScreen : public Runnable {
public:
	IdleScreen();
	virtual ~IdleScreen();
	void start();
	void stop();
};

#endif /* SRC_IDLESCREEN_H_ */
