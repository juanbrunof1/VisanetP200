/*
 * GUIWorker.h
 *
 *  Created on: 3 may. 2018
 *      Author: RaudiS1
 */

#ifndef SRC_UI_GUIWORKER_H_
#define SRC_UI_GUIWORKER_H_

class GUIWorker {
public:
	void cancel();
	void setLastRequestId(int uiRequestId);
	static GUIWorker *instance();
private:
	static GUIWorker *s_instance;
	GUIWorker();
	int uiRequestId;
};

#endif /* SRC_UI_GUIWORKER_H_ */
