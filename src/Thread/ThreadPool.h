/*
 * ThreadPool.h
 *
 *  Created on: 18 oct. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_THREAD_THREADPOOL_H_
#define SRC_THREAD_THREADPOOL_H_
#include "Thread.h"
#include <set>
class ThreadPool {
public:
	ThreadPool();
	virtual ~ThreadPool();
	void addThread(Thread* thread);
	void startAll();
	void stopAll();
private:
	std::set<Thread*> threads;
};

#endif /* SRC_THREAD_THREADPOOL_H_ */
