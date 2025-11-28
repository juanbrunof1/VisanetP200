/*
 * Thread.cpp
 *
 *  Created on: 9/6/2017
 *      Author: ArielG3
 */

#include "Thread.h"

pthread_mutex_t Thread::mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t Thread::mutex_send = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t Thread::mutex_idle = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t Thread::condition_var = PTHREAD_COND_INITIALIZER;
pthread_cond_t Thread::condition_var2 = PTHREAD_COND_INITIALIZER;
pthread_cond_t Thread::condition_send = PTHREAD_COND_INITIALIZER;
pthread_cond_t Thread::condition_idle = PTHREAD_COND_INITIALIZER;

 Thread::Thread(Runnable* p_work) : work(p_work){
	  //pthread_mutex_init(&mutex, NULL);
   }

   void Thread::start(){
       pthread_create(&id, NULL, (void* (*)(void*))&go, this);
   }

   void Thread::go(Thread *working_class){
	   working_class->work->operator ()();
   }

   int Thread::join(){
       return pthread_join(id, NULL);
   }

   Thread::~Thread(){
       //pthread_mutex_destroy(&mutex);
       pthread_exit(NULL);
   }

   void Thread::cancel(){
	   pthread_cancel(id);
   }
