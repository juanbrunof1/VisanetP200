// related header --------------------------------------------------------------------------------------
#include "context.h"
#include "../VHQ/VHQInterface.h"
// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------


using namespace core;

Context::Context() {
	this->paramsDB = NULL;
}

Context::~Context() {
	delete this->paramsDB;
	delete this->dictionary;
}


Context::CONTEXT_RESULT Context::initialize() {
	return SUCCESS;
}


Context::CONTEXT_RESULT Context::setParamsDB(std::string fileName) {
	delete this->paramsDB;

	this->paramsDB = new Database();
	if(!this->paramsDB) return FAILURE;

	if(this->paramsDB->openDB(fileName)!=Database::SUCCESS) return FAILURE;

	return SUCCESS;

}


Database* Context::getParamsDB() {
	return this->paramsDB;
}


void Context::setCommManager(CommWrapper *commManager) {
	this->commManager = commManager;
}

void Context::setEmvCtlsManager(EMVCtlsManager *emvCtlsManager) {
	this->emvCtlsManager = emvCtlsManager;
}

void Context::setEmvManager(EMVManager *emvManager) {
	this->emvManager = emvManager;
}

CommWrapper* Context::getCommManager() {
	return this->commManager;
}

void Context::setCurrentWorkflowName(std::string name) {
	this->currentWorkflowName = name;
}

std::string Context::getCurrentWorkflowName() {
	return this->currentWorkflowName;
}

void Context::setCurrentWorkflowID(int id) {
	this->currentWorkflowID = id;
}

int Context::getCurrentWorkflowID() {
	return this->currentWorkflowID;
}


EMVCtlsManager* Context::getEmvCtlsManager() {
	return this->emvCtlsManager;
}


EMVManager* Context::getEmvManager() {
	return this->emvManager;
}

Dictionary* Context::getDictionary() {
	return this->dictionary;
}

void Context::setDictionary(Dictionary* dictionary) {
	this->dictionary = dictionary;
}

void Context::setPrinterManager(PrinterManager* printerManager) {
	this->printerManager = printerManager;
}

PrinterManager* Context::getPrinterManager() {
	return this->printerManager;
}

void Context::setSecManager(SecurityManager* secManager) {
	this->secManager = secManager;
}

SecurityManager* Context::getSecManager() {
	return this->secManager;
}

void Context:: setVhqInterface(VHQIf* vhqInterface)
{
	this->vhqInterface = vhqInterface;
}

VHQIf* Context::getVhqInterface() 
{
	return this->vhqInterface;
}

void Context::setTimerManager(Timer* timers)
{
	this->timermanager = timers;
}

Timer* Context::getTimerManager()
{
	return this->timermanager;
}

void Context:: setCCPManager(CCPManager* ccpManager)
{
	this->ccpManager = ccpManager;
}

CCPManager* Context::getCCPManager() 
{
	return this->ccpManager;
}	

int Context::getEmvADKDspResult()
{
	return (*this->emvADKDspResult);
}

