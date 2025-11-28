/*
 * Thread.h
 *
 *  Created on: 9/6/2017
 *      Author: ArielG3
 */

#ifndef SRC_THREAD_THREAD_H_
#define SRC_THREAD_THREAD_H_
#include "Runnable.h"
#include <pthread.h>

/**
 *  @brief Posix Thread OOP Class Wrapper (C++)
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  23-06-2017
 */

class Thread
{
private:
  Runnable* work; /**< Target object run*/
  pthread_t id;	  /**< Poxis thread */

public:

   Thread(Runnable* p_work);

   virtual ~Thread();

   void start();

   static void go(Thread *working_class);

   int join();

   void cancel();

   static pthread_mutex_t mutex;
   static pthread_mutex_t mutex_send;
   static pthread_mutex_t mutex_idle;
   static pthread_cond_t condition_var;
   static pthread_cond_t condition_var2;
   static pthread_cond_t condition_send;
   static pthread_cond_t condition_idle;
};

#endif /* SRC_THREAD_THREAD_H_ */
