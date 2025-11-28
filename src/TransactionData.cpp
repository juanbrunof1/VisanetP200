// precompiled header
#include <algorithm>
#include "pch.h"
// related header --------------------------------------------------------------------------------------
#include "TransactionData.h"
#include "Utils/String.h"

// c/c++ system headers --------------------------------------------------------------------------------
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------

TransactionData::TransactionData() {

	recID_Currencies=0;
	recID_CardRanges=0;
	recID_Issuers=0;
	recID_IssuersGroups=0;
	recID_Acquirers=0;
	recID_Comms=0;
	recID_ISO8583=0;
	recID_Transactions=0;

	memset(card_pan, 0, sizeof(card_pan));
	memset(card_name, 0, sizeof(card_name));
	memset(card_exp_date, 0, sizeof(card_exp_date));
	memset(card_svc, 0, sizeof(card_svc));
	memset(card_disc_data, 0, sizeof(card_disc_data));

	baseAmount="";
	CVV2="";


	traceNumber="";
	terminalID="";
	merchantNumber="";

	trxType = TRX_TYPE_UNDEF;
	commandType = CMD_NO_COMMAND;
	lastCommandType = CMD_NO_COMMAND;
	entryMode = ENTRY_MODE_UNDEF;
	cardType = CARD_TYPE_UNDEF;
	emvTrxStatus = TRX_STATUS_UNDEF;
	fallBackEnabled = false;
	sentToHost = 0;
	isAmex = false;
	accountType = ACC_TYPE_CREDIT;

	this->restart = false;
	this->ecrComms = new CommVN();
	this->relatedTrx = NULL;
	this->isCommandProcessed = true;
	this->goToHomeDSP = false;

	#ifdef _P200
		this->itemMax = 10;
	#elif defined(_MX925) || defined(_P400)
		this->itemMax = 12;
	#endif

	this->itemCount = 0;
	this->timer.reset();

}

TransactionData::~TransactionData() {
	this->textVars.clear();
	this->intVars.clear();
	if(this->relatedTrx) delete this->relatedTrx;
}

std::string TransactionData::calculatePosEntryMode() {

	if(this->entryMode==ENTRY_MODE_MANUAL) return "011";
	if(this->entryMode==ENTRY_MODE_MSR) return "021";
	if(this->entryMode==ENTRY_MODE_CHIP) {
		if(this->fallBackEnabled)
			return "801";
		else
			return "051";
	}

	return "";

}

void TransactionData::setTextVar(std::string key, std::string value) {
	this->textVars[key] = value;
}

std::string TransactionData::getTextVar(std::string key) {
	return this->textVars[key];
}

void TransactionData::setIntVar(std::string key, int value) {
	this->intVars[key] = value;
}

int TransactionData::getIntVar(std::string key) {
	return this->intVars[key];
}

void TransactionData::removeTextVar(const std::string& key) {
	std::map<std::string, std::string>::iterator it = this->textVars.find(key);
	if (it != this->textVars.end()) {
		this->textVars.erase(it);
	}
}

void TransactionData::removeIntVar(const std::string& key) {
	std::map<std::string, int>::iterator it = this->intVars.find(key);
	if (it != this->intVars.end()) {
		this->intVars.erase(it);
	}
}

void TransactionData::setPurchaseItem(std::string value){
	this->itemCount += itemsHaveDescription(value) ? 2 : 1;
	while(this->itemCount > this->itemMax){
		this->itemCount -= itemsHaveDescription(this->purchaseItems.front()) ? 2 : 1;
		this->purchaseItems.erase(this->purchaseItems.begin());
	}
	this->purchaseItems.push_back(value);
}

bool TransactionData::itemsHaveDescription(std::string description){
	std::vector<std::string> parseData = String::split(description, '|');
	std::string descripcion = String::hasOnlySpaces(parseData[2]) ? "" : parseData[2];
	return descripcion.size() > 0;
}

std::string TransactionData::getPurchaseItem(unsigned int index){
	return this->purchaseItems.at(index);
}

unsigned int TransactionData::purchaseItemSize(){
	return this->purchaseItems.size();
}

void TransactionData::resetPurchaseItem(){
	this->purchaseItems.clear();
	this->itemCount = 0;
}

void TransactionData::removeLastPurchaseItem(){
	this->itemCount -= itemsHaveDescription(this->purchaseItems.back()) ? 2 : 1;
	this->purchaseItems.pop_back();
}


extern const std::string CF = "CF";
template <class type, std::string const& value>
bool SearchByPrefix(std::pair<std::string, type> const &pair) {
	return pair.first.compare( 0, value.size(), value) != 0;
}

void TransactionData::resetAll(){
		this->recID_Currencies=0;
		this->recID_CardRanges=0;
		this->recID_Issuers=0;
		this->recID_IssuersGroups=0;
		this->recID_Acquirers=0;
		this->recID_Comms=0;
		this->recID_ISO8583=0;
		this->recID_Transactions=0;


		memset(this->card_pan, 0, sizeof(this->card_pan));
		memset(this->card_name, 0, sizeof(this->card_name));
		memset(this->card_exp_date, 0, sizeof(this->card_exp_date));
		memset(this->card_svc, 0, sizeof(this->card_svc));
		memset(this->card_disc_data, 0, sizeof(this->card_disc_data));

		this->baseAmount="";
		this->CVV2="";


		this->traceNumber="";
		this->terminalID="";
		this->merchantNumber="";

		this->trxType = TRX_TYPE_UNDEF;
		this->commandType = CMD_NO_COMMAND;
		this->lastCommandType = CMD_NO_COMMAND;
		this->entryMode = ENTRY_MODE_UNDEF;
		this->cardType = CARD_TYPE_UNDEF;
		this->emvTrxStatus = TRX_STATUS_UNDEF;
		this->fallBackEnabled = false;
		this->sentToHost = 0;
		this->isAmex = false;
		this->isECR = false;
		this->restart = false;
		this->relatedTrx = NULL;
		this->itemCount = 0;

		std::map<std::string, std::string>::iterator it_text = this->textVars.begin();
		while ((it_text = std::find_if(it_text, this->textVars.end(), SearchByPrefix<std::string, CF>)) != this->textVars.end()){
			this->textVars.erase(it_text++);

		}

		std::map<std::string, int>::iterator it_int = this->intVars.begin();
		while ((it_int = std::find_if(it_int, this->intVars.end(), SearchByPrefix<int,CF>)) != this->intVars.end()){
			this->intVars.erase(it_int++);
		}

		tlvFields.clear();
		this->isCommandProcessed = true;
		this->goToHomeDSP = false;
		this->timer.reset();
}
