// related header --------------------------------------------------------------------------------------
#include "utils.h"
// c/c++ system headers --------------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string>

#ifdef _VRXEVO
#include <ssl2/SVC_NET.h>
#include <svc.h>
#else
#include <sys/time.h>
// jbf tempo #include <platforminfo_api.h>
#include <platforminfo_api.h>
#endif
// other libs headers ----------------------------------------------------------------------------------
#include <html/gui.h>
#include <log/liblog.h>
#include <sysinfo/sysinfo.h>

// project headers -------------------------------------------------------------------------------------

namespace core {
namespace utils {

unsigned long getTickCount() {
	struct timeval tv;
	if(gettimeofday(&tv, 0) != 0) return 0;
	return (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
}


std::string convertHexToASCII(unsigned char *input, size_t inputLen) {
	std::string output;
	char temp[2+1];

	for(int i=0; i<inputLen; i++) {
		sprintf(temp, "%02X", input[i]);
		output.append(temp);
	}

	return output;
}

void convertASCII2BCD(std::string value, unsigned char *output) {
	unsigned char ch;

	if(value.size()%2) return;

	for(int i=0; i<value.size(); i+=2) {
		if(!isdigit(value[i])) return;
		ch = (value[i] - 0x30) << 4;
		ch |= value[i+1] - 0x30;
		*output = ch;
		output++;
	}
}

/**
 *
 * @return Time in HHMMSS format
 */
std::string getTime() {
	char temp[6+1];
	time_t t = time(0);
	struct tm *_tm = localtime(&t);
	if (!_tm) return "";
	sprintf(temp, "%02d%02d%02d", _tm->tm_hour, _tm->tm_min, _tm->tm_sec);
	return temp;
}


/**
 *
 * @param format (YYYYMMDD, YYMMDD, YYYYMM, YYMM, MMDD)
 * @return
 */
std::string getDate(std::string format) {
	char temp[8+1];
	time_t t = time(0);
	struct tm *_tm = localtime(&t);
	if (!_tm) return "";

	if(format=="YYYYMMDD")
		sprintf(temp, "%04d%02d%02d", 1900+_tm->tm_year, _tm->tm_mon+1, _tm->tm_mday);
	else if(format=="YYMMDD")
		sprintf(temp, "%02d%02d%02d", _tm->tm_year%100, _tm->tm_mon+1, _tm->tm_mday);
	else if(format=="YYYYMM")
		sprintf(temp, "%04d%02d", 1900+_tm->tm_year, _tm->tm_mon+1);
	else if(format=="YYMM")
		sprintf(temp, "%02d%02d", _tm->tm_year%100, _tm->tm_mon+1);
	else if(format=="MMDD")
		sprintf(temp, "%02d%02d", _tm->tm_mon+1, _tm->tm_mday);
	else
		return "";

	return temp;
}



void convertASCII2Hex(std::string value, unsigned char* output, size_t* len) {
	char ch;
	int offset=0;

	for(int i=0; i<value.size(); i++) {
		ch = value[i];
		if(!isdigit(value[i])) {
			switch(value[i]) {
				case 'a':case 'A':
					ch=0x0a;
					break;
				case 'b':case 'B':
					ch=0x0b;
					break;
				case 'c':case 'C':
					ch=0x0c;
					break;
				case 'd':case 'D':
					ch=0x0d;
					break;
				case 'e':case 'E':
					ch=0x0e;
					break;
				case 'f':case 'F':
					ch=0x0f;
					break;
			}
		}

		if(i%2==0){
			output[offset] = ((ch<<4) & 0xf0);
		}
		else {
			output[offset] |= (ch & 0x0f);
			offset++;
		}
	}
	*len = offset;
}

std::string getUUID() {
	time_t t;
	char formattedUUID[37+1];

	srand((unsigned) time(&t));

	sprintf(formattedUUID, "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x", 	rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256,
																									rand()%256);

	return formattedUUID;

}

void trim(std::string& value) {
	// Remove leading spaces/tabs
	size_t startpos = value.find_first_not_of(" \t");
	if(std::string::npos != startpos ) {
		value = value.substr(startpos);
	}
	// Remove trailing spaces/tabs
	size_t endpos = value.find_last_not_of(" \t");
	if(std::string::npos != endpos ) {
	    value = value.substr( 0, endpos+1);
	}
}

int getScreenHeight() {
	int height;
	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_HEIGHT, &height);
	return height;
}


//TODO: Implement precision
std::string formatAmount(std::string currCode, std::string amount) {
	std::string formattedAmount = amount;

	while(formattedAmount.size()<3) formattedAmount.insert((size_t)0, 3-formattedAmount.size(), '0');
	formattedAmount.insert(formattedAmount.size()-2, 1, ',');
	if(amount.size()>5) formattedAmount.insert(formattedAmount.size()-6, 1, '.');
	if(amount.size()>8) formattedAmount.insert(formattedAmount.size()-10, 1, '.');
	return currCode + " " + formattedAmount;
}

std::string getTagFromTLV(std::string tag, std::string buffer, size_t tagsSize) {
	int i=0;
	unsigned char oneTagSize;
	std::string oneTag;
	std::string oneTagValue="";
	unsigned char* binBuffer = new unsigned char[buffer.size()/2];
	size_t binLen;
	char temp[4+1];

	if(!binBuffer) return oneTagValue;

	//910A48CE4048EA9CF1663030
	convertASCII2Hex(buffer, binBuffer, &binLen);

	while(i<binLen) {
		oneTag = "";
		if((binBuffer[i]&0x0F)==0x0F) {
			sprintf(temp, "%02X%02X", binBuffer[i++], binBuffer[i++]);
		}
		else {
			sprintf(temp, "%02X", binBuffer[i++]);
		}
		oneTag = temp;
		oneTagSize = binBuffer[i++];

		//LOGF_TRACE("TAG = %s  size = %d", oneTag.c_str(), oneTagSize);

		if(oneTag!=tag) {
			i+= oneTagSize;
			continue;
		}

		oneTagValue = "";
		for(int j=0; j<oneTagSize; j++) {
			sprintf(temp, "%02X", binBuffer[i++]);
			oneTagValue.append(temp);
		}

	}

	delete[] binBuffer;
	return oneTagValue;
}

void sysRestart() {
	vfisysinfo::sysReboot();
}

std::string getTerminalSerialNumber() {
	std::string serialNumber;
	vfisysinfo::sysGetPropertyString(vfisysinfo::SYS_PROP_HW_SERIALNO, serialNumber);
	return serialNumber;

}

bool checkLuhn(const std::string &acctNumber) {
    int acctLen = 0, index = 0;
    unsigned char chkSum = 0, value = 0;

    acctLen = acctNumber.length();

    for (index = (acctLen - 2); index >= 0; index -= 2) {
        value = (acctNumber[index] - '0') * 2;
        if (value >= 10)
            chkSum += (value % 10) + 1;
        else
            chkSum += value;

        if ((index - 1) < 0)
            break;
        else
            chkSum += (acctNumber[index - 1] - '0');
    }

    if (chkSum % 10)
        chkSum = ((chkSum / 10) + 1) * 10 - chkSum;
    else
        chkSum = 0;

    if ((acctNumber[acctLen - 1] - '0') == chkSum)
        return true;

    return false;
}


int getLastDayOfMonth(unsigned char month, unsigned int year) {
	tm dayofmonth= {0};
    dayofmonth.tm_year = year - 1900;
    dayofmonth.tm_mon = month; 							// zero based
    dayofmonth.tm_mday = 0;								//mktime returns last day of previous month if we use "0" for the "day" parameter.

    mktime(&dayofmonth);

    return dayofmonth.tm_mday;

}

unsigned short crc16(const unsigned char* data, size_t len) {
    unsigned char x;
    unsigned short crc = 0xFFFF;

    while (len--) {
        x = crc >> 8 ^ *data++;
        x ^= x>>4;
        crc = (crc << 8) ^ ((unsigned short)(x << 12)) ^ ((unsigned short)(x <<5)) ^ ((unsigned short)x);
    }
    return crc;
}

std::string nullToEmpty(char* data) {
	if(!data) return "";
	return std::string(data);
}

bool iEquals(const std::string str1, const std::string str2) {
	size_t sz = str1.size();
	if (str2.size() != sz) return false;
	for (int i = 0; i < sz; ++i) {
		if(tolower(str1[i]) != tolower(str2[i])) return false;
	}
	return true;
}

#ifdef _VRXEVO
bool isCtlsCapable() {
	int ctls_present;
	ctls_present = (SVC_INFO_PRESENT() & INFO_PRES_CTLS);
	return(ctls_present!=0);
}
#else
bool isCtlsCapable() {

   unsigned long size;
   PI_ctls_info_st info;

   if(platforminfo_get(PI_CTLS_INFO, &info,sizeof(info),&size)==PI_OK) {

	   if(info.exist)
		   return(true);
	   else
		   return(false);
   }
   return(false);
}
#endif

unsigned char calculateLRC(unsigned char* input, size_t len) {

    unsigned char LRC = 0;
    for (int i = 0; i < len; i++) {
        LRC ^= input[i];
    }
    return LRC;
}

bool lowResolution(){
	int disp_w, disp_h;

	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_WIDTH, &disp_w);
	vfigui::uiGetPropertyInt(vfigui::UI_DEVICE_HEIGHT, &disp_h);
	LOGF_TRACE("HEIGTH: %d WIDTH: %d",disp_h, disp_w);
	if(disp_w<=128 && disp_h<=64){
		return true;
	}else{
		return false;
	}

}


}
}
