/*
 * Utils.h
 *
 *  Created on: 4/7/2017
 *      Author: ArielG3
 */

#ifndef SRC_UTILS_H_
#define SRC_UTILS_H_

#include <memory>
#include <stdio.h>      /* printf */
#include <sstream>
#include <stdlib.h>     /* strtol */
#include <string.h>
#include <map>

class Utils
{
public:
	/*
	 * @brief Este metodo se encarga de calcular el tamaño del campo de Dato.
	 */
	static int lenEOT( unsigned char * BUFRCV){
		char lenghtDataField[5];
		int  inlenghtDataField= 0;

		memset( lenghtDataField, 0x00, sizeof(lenghtDataField));
		sprintf(lenghtDataField,"%02x%02x",(BUFRCV[4]), (BUFRCV[5]) );

		inlenghtDataField = int (strtol(lenghtDataField, NULL, 16));
		inlenghtDataField += 8;

		return inlenghtDataField;
	}

	//Convert ASCII to UTF8
	static std::string convertToUTF8(const std::string &s) {

		char c[2]={ 0x00,0x00 };
		std::ostringstream o;
		int hexChar;
	    int i;

	    for (i=0; i<s.size(); i++) {

	    	hexChar = (int)s[i];
	    	if ( hexChar <= 0x7F) { o << s[i]; }
	    	else if( hexChar<=0x7FF) {
	    		c[0] = (hexChar>>6)+192;
	    		c[1] = (hexChar&63)+128;
	    	    o << c[0] << c[1];
	    	}
	    }
	    return o.str();
	}


	static void convertASCII2Hex(std::string value, unsigned char* output, size_t* len) {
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


	static std::map<std::string,std::string> getTagsFromTLV(std::string buffer) {
		int i=0;
		unsigned char oneTagSize;
		std::string oneTag;
		std::string oneTagValue="";
		unsigned char* binBuffer = new unsigned char[buffer.size()/2];
		size_t binLen;
		char temp[4+1];

		std::map<std::string,std::string> tags;

		convertASCII2Hex(buffer, binBuffer, &binLen);

		while(i<binLen) {
			oneTag = "";
			if((binBuffer[i]&0x0F)==0x0F) {
				sprintf(temp, "%02X%02X", binBuffer[i], binBuffer[i + 1]);
				i+=2;
			}
			else {
				sprintf(temp, "%02X", binBuffer[i++]);
			}
			oneTag = temp;
			oneTagSize = binBuffer[i++];

			printf("TAG = %s  size = %d\n", oneTag.c_str(), oneTagSize);

			oneTagValue = "";
			for(int j=0; j<oneTagSize; j++) {
				sprintf(temp, "%02X", binBuffer[i++]);
				oneTagValue.append(temp);
			}

			tags[oneTag] = oneTagValue;
		}

		delete[] binBuffer;
		return tags;
	}

};


#endif /* SRC_UTILS_H_ */
