// related header --------------------------------------------------------------------------------------
#include "PurchaseView.h"
#include "../Utils/Converter.h"
#include "../Utils/Utils.h"
#include "../Utils/String.h"
#include "GUIWorker.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <sstream>
#include <iomanip>
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
#include <sys/time.h>

// project headers -------------------------------------------------------------------------------------

using namespace core;
using namespace vfigui;

PurchaseView::PurchaseView() {
	this->setHtmlTemplate("PurchaseView.html");
	this->total = 0;
	this->symbol = "$  ";
	this->totalLabel = "TOTAL";
}

void PurchaseView::setBodyTitle(std::string title) {
	this->bodyTitle = title;
}

void PurchaseView::setBodyMessage(std::string message) {
	this->bodyMessage = message;
}

void PurchaseView::addItem(std::string id, std::string name, std::string descripcion, char signo, long double price) {
	this->items.push_back(Item(id,name,descripcion,signo,price));
}

void PurchaseView::updateTotal(long double total){
	this->total = total;
}

void PurchaseView::setCurrencySymbol(std::string symbol){
	this->symbol = symbol;
}

void PurchaseView::prepareContent() {
	char tmp[25];

	values["header_title"] = this->headerTitle;
	values["body_header"] = this->bodyTitle;
	values["total"] = this->totalLabel;

	values["list_total_value"]= this->symbol  + " " + Converter::formatToThousands(this->total,',','.');

	sprintf(tmp, "%d", (int)BaseView::CANCEL);
	values["ret_code_cancel"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::TIMEOUT);
	values["ret_code_timeout"]=tmp;
}

void PurchaseView::preparePage() {
	std::list<Item>::iterator it = this->items.begin();
	JSObject jsobj;
	int j=0;

	#if defined(_MX925) || defined(_P400)
		LOGF_TRACE("_MX925");
		std::string colorsTable[] = {"#000000","#000000","#FF8C00","#FF0000","#1ACEF6","#FF0000"};
	#endif

	while (it != this->items.end()) {
		jsobj[j]("id") = (*it).id; // add or remove
		#if defined(_MX925) || defined(_P400)
			jsobj[j]("color") = colorsTable[Converter::StrToInt<int>((*it).id)]; // add or remove
			jsobj[j]("name") = Utils::convertToUTF8((*it).name);
		#elif _P200
			jsobj[j]("name") = Utils::convertToUTF8((*it).name).substr(0,15);
		#endif
		jsobj[j]("description") = Utils::convertToUTF8((*it).descripcion);
		jsobj[j]("currency") = "";
		jsobj[j]("price") = (this->symbol + " " + ((*it).signo == '+' ? "" : "-") + Converter::formatToThousands(((*it).price),',','.'));
		j++;
		++it;
	}

	values["items"] = jsobj.dump();
}


PurchaseView::VIEW_RESULT PurchaseView::showAsync() {
	if(this->htmlTemplate.empty()) return ERROR;

	this->prepareContent();
	this->preparePage();

	#if defined(_MX925) || defined(_P400)
		std::string css_save;
		uiGetPropertyString(UI_PROP_CSS,css_save);
		uiSetPropertyString(UI_PROP_CSS,"default_style.css");
	#endif

	this->trxID = uiInvokeURLAsync(this->values, this->htmlTemplate,&this->uiAsyncCall_CB);

	#if defined(_MX925) || defined(_P400)
		uiSetPropertyString(UI_PROP_CSS,css_save);
	#endif

	return OK;
}

void PurchaseView::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) {

	if (type == UI_CB_STATISTICS) {
		const vfigui::UIStatistics& s = uidata.statistics();
		LOGF_TRACE("##### Called back for request %d statistics. "
				   "CSS: %lums, HTML: %lums, draw: %lums, total: %lums",
				   uidata.txn_id(),
				   (s.css - s.start).ms(), (s.html - s.css).ms(), (s.draw - s.html).ms(), (s.draw - s.start).ms());
	}

	if(type == UI_CB_LOAD || type == UI_CB_UPDATE || type == UI_CB_RESULT){
		uiInvokeCancelAsync(uidata.txn_id() );
	}

}

long tickCount(){
	struct timeval tp;
	gettimeofday(&tp, NULL);
	long ms = tp.tv_sec * 1000 + tp.tv_usec / 1000;
	return ms;
}

PurchaseView::VIEW_RESULT PurchaseView::show() {
	if(this->htmlTemplate.empty()) return ERROR;


	long ms0 = tickCount();

				this->prepareContent();

	long ms1 = tickCount();

				this->preparePage();

	long ms2 = tickCount();

				int res = uiInvokeURL(this->values, this->htmlTemplate);

	long ms3 = tickCount();

	LOGF_TRACE("================================TIME PREPARE CONTENT  	%lu ms", ms1 - ms0);
	LOGF_TRACE("================================TIME PREPARE PAGE 		%lu ms", ms2 - ms1);
	LOGF_TRACE("================================TIME INVOKE URL	 		%lu ms", ms3 - ms2);
	LOGF_TRACE("================================TIME ALL  				%lu ms", ms3 - ms0);
	return OK;
}

