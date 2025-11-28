#ifndef CORE_UI_GENERALVIEW_H_INCLUDED
#define CORE_UI_GENERALVIEW_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "BaseView.h"

namespace core 
{
	class GeneralView : public BaseView 
	{
		public:
			GeneralView(std::string html_template);	
			void setValueContent (std::string key , std::string value); 
			virtual VIEW_RESULT show();
		private:
			virtual void prepareContent();
	};

}

#endif
