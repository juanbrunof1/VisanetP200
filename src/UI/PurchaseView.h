#ifndef SRC_UI_PURCHASEVIEW_H_INCLUDED
#define SRC_UI_PURCHASEVIEW_H_INCLUDED

// project headers -------------------------------------------------------------------------------------
// c/c++ system headers --------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include <UI/BaseView.h>
#include <list>
// forward declarations -------------------------------------------------------------------------------------


/**
 *  @brief PurchaseView For Order Sale
 *  @author Raudi Agdel Bacallao Sanchez RaudiS1@verifone.com
 *  @date  30-06-2017
 */


class PurchaseView : public core::BaseView {
	public:

		PurchaseView();
		void setBodyTitle(std::string title);
		void setBodyMessage(std::string message);
		void addItem(std::string id, std::string name, std::string descripcion, char signo, long double price);
		void updateTotal(long double total);
		void setCurrencySymbol(std::string symbol);
		virtual VIEW_RESULT show();
		virtual VIEW_RESULT showAsync();
		void abort();

	private:
		class Item {
		public:
			Item(std::string id, std::string name, std::string descripcion, char signo, long double price) :
					id(id), name(name), descripcion(descripcion), signo(signo), price(price) {
			}
			std::string id;
			std::string name;
			std::string descripcion;
			char signo;
			long double price;
		};




		std::list<Item> items;
		void preparePage();
		virtual void prepareContent();
		static void uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata);

		long double total;
		std::string symbol;
		std::string totalLabel;
		std::string bodyTitle;
		std::string bodyMessage;

};


#endif
