#include <string>
#include "AlertView.h"
#include <list>

class AlertViewTimeOut : public AlertView {
	public:
		AlertViewTimeOut();
		void setHideButtons(bool visibility = false);  // false - HIDDED  //
													   // true  - VISIBLE //
		void setTimeOut(int timeOut);

	private:
		virtual void prepareContent();
		bool buttonsVisibility;
		int timeOut;

};

