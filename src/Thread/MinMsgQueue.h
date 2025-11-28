/*
 * MinMsgQueue.h
 *
 *  Created on: 10/7/2017
 *      Author: RaudiS1
 */

#ifndef SRC_MINMSGQUEUE_H_
#define SRC_MINMSGQUEUE_H_
#include <pthread.h>
#include <list>
template<class T> class MinMsgQueue {

   std::list<T> queue;

   pthread_mutex_t mutex;
   pthread_cond_t  cond;

   MinMsgQueue(const MinMsgQueue&);
   void operator=(const MinMsgQueue &);

 public:
   MinMsgQueue() {
      pthread_mutex_init(&mutex,0);
      pthread_cond_init(&cond,0);
   }

   virtual ~MinMsgQueue() {
      pthread_cond_destroy(&cond);
      pthread_mutex_destroy(&mutex);
   }

   virtual void send(const T &msg) {
      pthread_mutex_lock(&mutex);
      queue.push_back(msg);
      pthread_cond_signal(&cond);
      pthread_mutex_unlock(&mutex);
   }

   virtual void receive(T &msg) {
      pthread_mutex_lock(&mutex);
      while(queue.empty()) {
    	  //jbf tempo usleep(50);		  
    	  pthread_cond_wait(&cond,&mutex);
      }
      msg=queue.front();
      queue.pop_front();
      pthread_mutex_unlock(&mutex);
   }

   virtual bool empty() {
      bool r;
      pthread_mutex_lock(&mutex);
      r=queue.empty();
      pthread_mutex_unlock(&mutex);
      return r;
   }
};



#endif /* SRC_MINMSGQUEUE_H_ */
