#include <string>
#include <UI/BaseView.h>
#include <list>

class AlertView : public core::BaseView {
	public:
		typedef enum {
			TYPE_OK,
			TYPE_WARNING,
			TYPE_ERROR,
			TYPE_INFO,
			TYPE_YES_NO,
			TYPE_NONE
		} ALERT_VIEW_TYPE;

		AlertView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		virtual VIEW_RESULT show(ALERT_VIEW_TYPE alertViewType);

	protected:
		virtual void prepareContent();
		std::string bodyTitle;
		std::string bodyMessage;
		ALERT_VIEW_TYPE alertViewType;

};

