#ifndef CORE_ISO8583_ISO8583FIELDMESSAGE_H_INCLUDED
#define CORE_ISO8583_ISO8583FIELDMESSAGE_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <map>
#include <string>
#include <vector>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "ISO8583Defs.h"
#include "ISO8583FieldDef.h"

namespace core {

	class ISO8583Message {

		public:
			typedef enum  	{	SUCCESS=0,
								FAILURE=1}  ISO8583_RESULT;
			ISO8583Message();
			ISO8583FieldDef* getFieldDef(ISO8583Bits fieldID);
			void setFieldDef(ISO8583Bits id, ISO8583FieldDef fieldDef);
			void setBitmap(unsigned char *priBitmap, unsigned char *secBitmap);
			void setTPDU(std::string tpdu);
			void setMsgType(std::string msgType);
			bool isFieldInBitmap(unsigned char bitNum);
			void resetFieldInBitmap(unsigned char bitNum);
			void setFieldInBitmap(int bitNum);
			void setFieldValue(ISO8583Bits id, std::string value);
			std::string getFieldValue(ISO8583Bits id);
			void enableReversal();
			void disableReversal();

			ISO8583_RESULT serialize(unsigned char **output, size_t *size);
			ISO8583_RESULT deserialize(unsigned char *input, size_t size, bool useDefaultValidation);

			virtual ISO8583_RESULT load(void* transactionData)=0;
			virtual ISO8583_RESULT unload(void* transactionData)=0;

			bool buildReversal;
			bool isBatchUpload;
			bool isLastBatch;

		protected:

			std::map<ISO8583Bits, ISO8583FieldDef> fieldDefTable;
			std::map<ISO8583Bits, std::string> fieldValues;

			unsigned char bitmap[16];
			std::string tpdu;
			std::string msgType;
			std::vector<unsigned char> packet;


			void buildDefaultFieldsDefTable();
			bool encodeField(ISO8583Bits id, unsigned char *output, size_t *len);
			bool decodeField(ISO8583Bits id, unsigned char *input, size_t inputLen, size_t *len);


			void convertASCII2BCD(std::string value, unsigned char *output);
			void convertASCII2CBCD(std::string value, unsigned char *output, size_t *size);
			void convertASCII2HEX(std::string value, size_t len, unsigned char *output);

	};
}
#endif
