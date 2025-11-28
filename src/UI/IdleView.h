#ifndef SRC_UI_IDLEVIEW_H_
#define SRC_UI_IDLEVIEW_H_
#include <UI/BaseView.h>
#include "../Thread/MinMsgQueue.h"
/**
 *  @brief IdleView Class Interface
 *
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  20-10-2017
 */

class IdleView{
	virtual core::BaseView::VIEW_RESULT showAsync(MinMsgQueue<int>& queue) = 0;
	virtual void abort() = 0;
};



#endif /* SRC_UI_IDLEVIEW_H_ */
