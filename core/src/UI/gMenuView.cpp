
// related header --------------------------------------------------------------------------------------
#include "gMenuView.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include "string.h"
#include <stdlib.h>
#include <unistd.h>
// other libs headers ----------------------------------------------------------------------------------
#include <log/liblog.h>
#include <html/gui.h>
#include <evt/libevt.h>
// project headers -------------------------------------------------------------------------------------
#include "../Application/Events.h"
#include "InputView.h"
#include "GeneralView.h"




using namespace core;
using namespace vfigui;



gMenuView::gMenuView() 
{
	menu.clear();
	values.clear();
	htmltemplate.clear();
	trxID = 0;
	memset(idx,0,sizeof idx);
	idx[0]=0x20;
}

gMenuView::~gMenuView() {}

int gMenuView::inDrawMainMenu ( )
{
	int result = FAILURE;
	
	std::string item;

	LOGF_TRACE("inDrawMainMenu");

	if (menu.find ("main") !=  menu.end())	
	{
		htmltemplate = "IdleMenu.html";
		for (vfiipc::JSObject::iterator it=menu["main"].begin(); it!=menu["main"].end(); ++it)
		{
			LOGF_TRACE("title = %s	WfId=%ld  isprotected=%ld",it->first.c_str(),it->second("WfId").getInt(),it->second("isprotected").getInt());
			item.clear();
			item = "id" + it->second("WfId").getString();
			values [item]=it->first.c_str();
				
		}

		result =  showAsync (); 
	}

	LOGF_TRACE("option [%d]",result);

	return (result);
	
}

int gMenuView:: inDrawSubMenu (int parentMenuID )
{	
	char strparentId[10]={0};
	std::string title;
	int  result = FAILURE;
	
	LOGF_TRACE("inDrawSubMenu");
	
	LOGF_TRACE("parentMenuID = %d",parentMenuID);

	sprintf(strparentId,"%d",parentMenuID);

	if (menu.find (strparentId) !=  menu.end())
	{	
		for (vfiipc::JSObject::iterator it=menu["main"].begin(); it!=menu["main"].end(); ++it)
		{
			LOGF_TRACE("title = %s  WfId=%ld  isprotected=%ld",it->first.c_str(),it->second("WfId").getInt(),it->second("isprotected").getInt());
			if(parentMenuID == it->second("WfId").getInt())
			{
				title = it->first;
				break;
			}
		}

		CurrentSubmenuId = parentMenuID;
		//abort ();             //Daee 25/01/2017
		
		menuView.clearMenu(); //Daee 06/12/2016
		inAddItemsSubmenus (parentMenuID); //Daee 20/12/2016
		menuView.setRootTitle(title);
		menuView.showAsync();
		
		CurrentSubmenuId = -1;;
		result = SUCCESS;
	}
	
	return result;
}

int gMenuView:: inSetIdleContent ( std::string key , std::string value)
{
	LOGF_TRACE ("inSetIdleContent  -  %s = %s",key.c_str() , value.c_str() );
	values[key]=value;
	return SUCCESS;
}

int gMenuView:: movnextpage ( )
{	
	menuView.moveNextPage();
	return SUCCESS;
}

int gMenuView:: movprevpage ( )
{	
	menuView.movePrevPage();
	return SUCCESS;
}

int gMenuView:: movhomepage ( )
{
	menuView.moveHomePage();
	return SUCCESS;
}

int gMenuView::inAddItemMenu (int parentMenuID , std::string title , int WfId , int isprotected)
{
	char parentId[5]={0};
	std::string idxTitle=idx;
	LOGF_TRACE("inAddItemMenu");
	
	LOGF_TRACE("parentMenuID = %d",parentMenuID);
	LOGF_TRACE("title        = %s",title.c_str());
	LOGF_TRACE("WfId         = %d",WfId);
	LOGF_TRACE("isprotected  = %d",isprotected);
	LOGF_TRACE("idx          = %x",idx[0]);

	sprintf(parentId,"%d",parentMenuID);
	idxTitle+=title;

	menu[parentId](idxTitle)("WfId")        = WfId;
	menu[parentId](idxTitle)("isprotected") = isprotected;
	idx[0]++;
	
	return SUCCESS;
}

int gMenuView::inAddItemMenu (std::string title , int WfId , int isprotected)
{
	LOGF_TRACE("inAddItemMenu");
	LOGF_TRACE("title        = %s",title.c_str());
	LOGF_TRACE("WfId         = %d",WfId);
	LOGF_TRACE("isprotected  = %d",isprotected);
	
	menu["main"](title)("WfId")        = WfId;
	menu["main"](title)("isprotected") = isprotected;
	
	return SUCCESS;
}

int gMenuView::inAddItemsSubmenus (int parentMenuID)
{
	
	char strparentId[10]={0};
	std::string stItem;
	LOGF_TRACE("inAddItemsSubmenus");
	LOGF_TRACE("parentMenuID  = %d",parentMenuID);
	LOGF_TRACE("CurrentSubmenuId  = %d",CurrentSubmenuId);

	sprintf(strparentId,"%d",parentMenuID);
	
	if (menu.find (strparentId) !=  menu.end())
	{
		for (vfiipc::JSObject::iterator it=menu[strparentId].begin(); it!=menu[strparentId].end(); ++it)
		{
			stItem = it->first.substr(1);	//Daee 20/02/2017
			LOGF_TRACE("title = %s  WfId=%ld  isprotected=%ld",stItem.c_str(),it->second("WfId").getInt(),it->second("isprotected").getInt());

			if(	CurrentSubmenuId == parentMenuID)
			{
				menuView.addMenuItem( stItem.c_str() ,(int)it->second("WfId").getInt(),it->second("isprotected").getInt());
			}
			else
			{
				menuView.addMenuItem( stItem.c_str() ,(int)it->second("WfId").getInt(),it->second("isprotected").getInt(),parentMenuID );
			}
			inAddItemsSubmenus (it->second("WfId").getInt());
		}
	}
	
	
	return SUCCESS;
}


int gMenuView::inClearMenu() 
{
	menu.clear();
	return SUCCESS;
}

int gMenuView::showAsync( ) 
{
	if(htmltemplate.empty()) 
		return FAILURE;
	
	this->trxID = uiInvokeURLAsync(this->values, this->htmltemplate, &gMenuView::uiAsyncCall_CB, (void*)this);
	
	return SUCCESS;
}

void gMenuView::uiAsyncCall_CB(void *data, vfigui::UICBType type, vfigui::UICBData &uidata) 
{

	LOGF_TRACE("uiAsyncCall_CB = %d   type = %d", uidata.result(), type);
	
	gMenuView* thisObject = (gMenuView*)data;

	int result;

	result = uidata.result();
	if(type!=UI_CB_RESULT) return;
	//if(result==-8) return;					// UI_ERR_CANCELLED. Sucede cuando se displaya otro HTML estando activo el MenuView. Caso workflow BOOT, que
												// se dispara automáticamente, sin acción del menú.
	if(result==-8) 
	{
		LOGF_TRACE("GET TRXID = %d", thisObject->trxID);
		uiInvokeCancel(thisObject->trxID);
		return;
	}

	
	// TODO: REVD SHOW SUBMENU HERE!!!! ? 
	if(thisObject->verifyPassword(result))
	{
		if (thisObject->inDrawSubMenu (result) != SUCCESS )  //4 Not parentId return id value (other keys or direct Operation from html)
		{
			Event event;
			memset(&event, 0, sizeof(Event));
			event.id = evt_make_uid(1, EVT_GUI);
			memcpy(event.raised_data, &result, sizeof(int));
			evt_raise(&event);
			return;
		}
	}
	else
	{
		thisObject->showAsync ();
	}

	return;
}



int gMenuView::inDisplayVideoInit ( )
{
	int result = SUCCESS;
	std::string submenu;
	core::GeneralView displayVideo("video.html");

	LOGF_TRACE("inDisplayVideoInit");
	
	result =  displayVideo.show();

	return (result);
}

void gMenuView::setPasswordOptions(std::string prompt, std::string password) 
{
	this->passwordPrompt = prompt;
	this->password = password;
}

bool gMenuView::verifyPassword(int id_main) //for principal idle buttons
{
	InputView passView;
	bool isProtected = false;
	std::string title;

	LOGF_TRACE("verifyPassword  id_main=%d",id_main);

	for (vfiipc::JSObject::iterator it=menu["main"].begin(); it!=menu["main"].end(); ++it)
	{
		LOGF_TRACE("title = %s  WfId=%ld  isprotected=%ld",it->first.c_str(),it->second("WfId").getInt(),it->second("isprotected").getInt());

		if(id_main == it->second("WfId").getInt())
		{
			title = it->first;
			isProtected = it->second("isprotected").getInt();
			break;
		}
	}

	if(isProtected)
	{
		passView.setHeaderTitle(title);
		passView.setBodyTitle(this->passwordPrompt);
		passView.showPasswordIcon();
		passView.setInputType(core::InputView::PASSWORD);
		passView.setInputMaxLen(this->password.size());
		passView.setAllowedChars("0123456789");

		if( passView.show()!= BaseView::OK ) return false;
		if( passView.getVarValue("inputfield" )!=this->password) return false;
	}

	return true;
}



void gMenuView::abort() 
{
	if(this->trxID != 0)
	{
		uiInvokeCancel(this->trxID);
		this->trxID = 0;
	}
	menuView.abort();	
}
//Daee 08/11/2016




