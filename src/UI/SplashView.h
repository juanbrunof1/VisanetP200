// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>


class SplashView : public core::BaseView {
	public:

		SplashView();
		void setBodyTitle(std::string title);
		void setProgress(unsigned char progress);
		virtual VIEW_RESULT show();

	private:
		virtual void prepareContent();
		std::string bodyTitle;
		unsigned char progress;

};


