/*
 * Worker.h
 *
 *  Created on: 9/6/2017
 *      Author: ArielG3
 */

#ifndef SRC_THREAD_RUNNABLE_H_
#define SRC_THREAD_RUNNABLE_H_

class Runnable {
public:
	Runnable();
	virtual ~Runnable();
	virtual void start() = 0;
	void operator () ();
};

#endif /* SRC_RUNNABLE_WORKER_H_ */
