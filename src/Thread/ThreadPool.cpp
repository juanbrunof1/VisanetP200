/*
 * ThreadPool.cpp
 *
 *  Created on: 18 oct. 2017
 *      Author: RaudiS1
 */

#include "ThreadPool.h"

ThreadPool::ThreadPool() {
	// TODO Auto-generated constructor stub

}

ThreadPool::~ThreadPool() {
	// TODO Auto-generated destructor stub
}


void ThreadPool::addThread(Thread* thread) {
	this->threads.insert(thread);
}

void ThreadPool::startAll() {
	// TODO Auto-generated destructor stub
}

void ThreadPool::stopAll() {
	// TODO Auto-generated destructor stub
}
