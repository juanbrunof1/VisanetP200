// related header --------------------------------------------------------------------------------------
#include "MenuView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include "string.h"
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
#include <evt/libevt.h>
#include <html/gui.h>
#include <log/liblog.h>
// project headers -------------------------------------------------------------------------------------
#include "../Application/Events.h"
#include "InputView.h"
#include "../Utils/utils.h"
#include <ctime>
#include <string>

using namespace core;
using namespace vfigui;

time_t MenuView::lastActivity;

MenuView::MenuView() {
	int dev_height = 0;

	//TODO : ver otras métricas
	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_HEIGHT, &dev_height);
	if(dev_height == 480) this->maxItemsPerPage = 9;
	else if(dev_height == 240) this->maxItemsPerPage = 4;
	else if(dev_height == 64) this->maxItemsPerPage = 3;
	else this->maxItemsPerPage=5;

	this->setHtmlTemplate("MenuView.html");
	this->currentPage = 1;
	this->currentParentMenu = NULL;
	this->currentMenuItems = &this->menuItems;
	this->trxID = 0;
}

void MenuView::setRootTitle(std::string title) {
	this->rootTitle = title;
}

void MenuView::prepareContent() {
	char tmp[5];
	if(this->currentPage>1) return;

	values["bttn_prev"]="Prev";
	values["bttn_next"]="Next";

	sprintf(tmp, "%d", (int)BaseView::PREV);
	values["ret_code_prev"]=tmp;

	sprintf(tmp, "%d", (int)BaseView::NEXT);
	values["ret_code_next"]=tmp;


	sprintf(tmp, "%d", (int)BaseView::BACK);
	values["ret_code_home"]=tmp;

	sprintf(tmp, "%d", (int) BaseView::CANCEL);
	values["ret_code_cancel"] = tmp;

	values["bttn_ok_enability"] = "enabled";
	sprintf(tmp, "%d", (int) BaseView::OK);
	values["ret_code_ok"] = tmp;

	if (this->currentParentMenu) {
		values["bttn_home_enability"] = "enabled";
		values["header_title"] = this->headerTitle;
	}
	else {
		values["bttn_home_enability"]="disabled";
		values["header_title"] = this->rootTitle;
	}

	values["timer_value"]="-1ms";

	values["bttn_cancel_enability"]="enabled";
}

void MenuView::processNavEnability() {
	int navenability = 0;
	if(this->currentParentMenu) navenability += PARENT_MENU;
	if(this->nextPageAvailable()) navenability += NEXT_PAGE_MENU;
	if(this->prevPageAvailable()) navenability += PREV_PAGE_MENU;

	char navimg[20];

	sprintf(navimg, "Nav%d.png", navenability);
	LOGF_TRACE("Nav enability image is %s (%d)", navimg, navenability);
	values["nav_img"]= navimg;
}

BaseView::VIEW_RESULT MenuView::showAsync() {
	if(this->htmlTemplate.empty()) return ERROR;
	this->prepareContent();
	this->preparePage();
	lastActivity = time(0);

	this->trxID = uiInvokeURLAsync(this->values, this->htmlTemplate, &MenuView::uiAsyncCall_CB, (void*)this);
	return OK;
}

void MenuView::abort() {

	if(this->trxID != 0)
	{
		uiInvokeCancel(this->trxID);
		this->trxID = 0;
	}
}

void MenuView::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) {
	LOGF_TRACE("uiAsyncCall_CB = %d   type = %d", uidata.result(), type);
	MenuView* thisObject = (MenuView*)data;

	lastActivity = time(0);

	int result;
	MenuItem* selectedMenuItem;

	result = uidata.result();
	if(type!=UI_CB_RESULT) return;
	//if(result==-8) return;					// UI_ERR_CANCELLED. Sucede cuando se displaya otro HTML estando activo el MenuView. Caso workflow BOOT, que
												// se dispara automáticamente, sin acción del menú.
	if(result==-8) {
		LOGF_TRACE("GET TRXID = %d", thisObject->trxID);
		uiInvokeCancel(thisObject->trxID);
		return;
	}

	if(result==PREV) {
		if(thisObject->prevPageAvailable()) thisObject->currentPage--;
	}
	else if(result==NEXT) {
		if(thisObject->nextPageAvailable()) thisObject->currentPage++;
	}
	else if(result==BACK) {
		thisObject->currentParentMenu = NULL;
		thisObject->currentPage = 1;
	} else if (result == CANCEL || result == OK) {
		printf("Returned OK or Cancel\n");
		Event event;
		memset(&event, 0, sizeof(Event));
		event.id = evt_make_uid(1, EVT_GUI);
		memcpy(event.raised_data, &result, sizeof(int));
		evt_raise(&event);
		return;
	}
	else {
		selectedMenuItem = thisObject->findMenuItem(thisObject->currentMenuItems, result, 0);
		if(selectedMenuItem->passProtected) {
			if(!thisObject->verifyPassword(selectedMenuItem->label)) {
				thisObject->currentParentMenu = NULL;
				thisObject->currentPage = 1;
				thisObject->showAsync();
				return;
			}
		}
		if(selectedMenuItem->children.size()>0) {
			thisObject->currentParentMenu = selectedMenuItem;
			thisObject->currentPage = 1;
			thisObject->headerTitle = selectedMenuItem->label;
		}
		else {
			Event event;
			memset(&event, 0, sizeof(Event));
			event.id = evt_make_uid(1, EVT_GUI);
			memcpy(event.raised_data, &result, sizeof(int));
		    evt_raise(&event);
		    return;
		}
	}


	thisObject->showAsync();

}

void MenuView::moveNextPage() {
	if(!this->nextPageAvailable()) return;
	this->currentPage++;
	this->showAsync();
}

void MenuView::movePrevPage() {
	if(!this->prevPageAvailable()) return;
	this->currentPage--;
	this->showAsync();
}

void MenuView::moveHomePage() {
	//if(!this->prevPageAvailable() || this->currentParentMenu) return;
	this->currentPage = 1;
	this->currentParentMenu = NULL;
	//this->showAsync();
}

/**
 *
 */
void MenuView::preparePage() {
	int numKey=1;
	int j=0;
	char temp[5+1];
	JSObject jsobj;
	int items=0;

	if(!this->currentParentMenu)
		this->currentMenuItems = &this->menuItems;
	else
		this->currentMenuItems = &this->currentParentMenu->children;

	for(int i=(currentPage-1)*this->maxItemsPerPage; i<currentMenuItems->size();i++) {
		LOGF_TRACE("LABEL = %s", (*currentMenuItems)[i].label.c_str());
		sprintf(temp, "%d", numKey++);
		if(numKey>9) numKey=1;
		jsobj[j]("text")=(*currentMenuItems)[i].label;
		jsobj[j]("num_key")=temp;
		jsobj[j]("retcode")=(*currentMenuItems)[i].value;
		j++;
		items++;
		if(items>=this->maxItemsPerPage) break;
	}

	values["select_items"] = jsobj.dump();

	LOGF_TRACE("SELECTED ITEMS = %s", jsobj.dump().c_str());

	if(this->prevPageAvailable()) values["bttn_prev_page_enability"]="enabled";
	else values["bttn_prev_page_enability"]="disabled";

	if(this->nextPageAvailable()) values["bttn_next_page_enability"]="enabled";
	else values["bttn_next_page_enability"]="disabled";

	processNavEnability();
}

/**
 *
 * @return
 */
bool MenuView::nextPageAvailable() {
	if(this->currentPage*this->maxItemsPerPage<this->currentMenuItems->size()) return true;
	return false;
}

/**
 *
 * @return
 */
bool MenuView::prevPageAvailable() {
	if(this->currentPage>1) return true;
	return false;
}


void MenuView::addMenuItem(std::string label, int id, bool passProtected) {
	MenuItem item;
	item.label = label;
	item.value = id;
	item.passProtected = passProtected;
	this->menuItems.push_back(item);
}

void MenuView::addMenuItem(std::string label, int id, bool passProtected, int parentID) {
	MenuItem item;
	item.label = label;
	item.value = id;
	item.passProtected = passProtected;
	MenuItem *parentMenuItem;

	parentMenuItem = this->findMenuItem(&this->menuItems, parentID, true);
	if(!parentMenuItem) return;
	parentMenuItem->children.push_back(item);
}

void MenuView::cleanMenu(){
	this->menuItems.clear();
	this->currentMenuItems = NULL;
	this->currentParentMenu = NULL;
	this->trxID = 0;
}

MenuView::MenuItem* MenuView::findMenuItem(std::vector<MenuItem>* menuItems, int menuItemID, bool recursively) {
	std::vector<MenuItem>::iterator it;
	MenuItem* foundMenuItem;
	for(it = menuItems->begin(); it!=menuItems->end(); it++) {
		if((*it).value == menuItemID) {
			return &(*it);
		}
		else {
			if(recursively) {
				foundMenuItem = findMenuItem(&(*it).children, menuItemID, recursively);
				if(foundMenuItem) return foundMenuItem;
			}
		}
	}
	return NULL;
}


std::vector<MenuView::MenuItem>* MenuView::getMenuChildren(std::vector<MenuItem>* menuItems, int parentMenuID) {
	std::vector<MenuItem>::iterator it;
	std::vector<MenuItem>* children;
	for(it = menuItems->begin(); it!=menuItems->end(); it++) {
		if((*it).value == parentMenuID) {
			return &(*it).children;
		}
		else {
			children = getMenuChildren(&(*it).children, parentMenuID);
			if(children) return children;
		}
	}
	return NULL;
}

void MenuView::setPasswordOptions(std::string prompt, std::string password) {
	this->passwordPrompt = prompt;
	this->password = password;
}

bool MenuView::verifyPassword(std::string viewTitle) {
	InputView passView;
	passView.setHeaderTitle(viewTitle);
	passView.setBodyTitle(this->passwordPrompt);
	passView.showPasswordIcon();
	passView.setInputType(core::InputView::PASSWORD);
	passView.setInputMaxLen(this->password.size());
	passView.setAllowedChars("0123456789");

	if(passView.show()!=OK) return false;
	if(passView.getVarValue("inputfield")!=this->password) return false;

	return true;

}

void MenuView::clearMenu ()
{
	static std::vector<MenuItem>* currentMenuItms=&menuItems;

	LOGF_TRACE ("clearMenu");

	clearAllMenus (currentMenuItms);
	currentParentMenu = NULL;
	currentPage=1;

}

void MenuView::clearAllMenus (std::vector<MenuItem>* currentMenuItms)
{
	
	LOGF_TRACE ("clearAllMenus");
	LOGF_TRACE ("currentMenuItms->size=%d",currentMenuItms->size());

	if(! currentMenuItms->empty() )
	{
		for(int i=0 ; i<currentMenuItms->size() ; i++ ) 
		{
			if(! (*currentMenuItms)[i].children.empty() )
			{
				clearAllMenus (&(*currentMenuItms)[i].children);
			}
		}
		currentMenuItms->clear();
	}
	
	
}


