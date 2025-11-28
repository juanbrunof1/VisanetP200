#ifndef CORE_ISO8583_ISO8583FIELDDEF_H_INCLUDED
#define CORE_ISO8583_ISO8583FIELDDEF_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <cstddef>
#include <string>
// other libs headers ----------------------------------------------------------------------------------
// project headers -------------------------------------------------------------------------------------
#include "ISO8583Defs.h"

namespace core {

class ISO8583FieldDef {
	public:
		ISO8583FieldDef(ISO8583Bits id, ISO8583FieldEncoding encoding, size_t len);
		ISO8583FieldDef(ISO8583Bits id, ISO8583FieldEncoding encoding, size_t len, std::string name);
		ISO8583FieldDef();
		~ISO8583FieldDef();

		ISO8583FieldEncoding getEncoding();
		void setEncoding(ISO8583FieldEncoding encoding);

		size_t getLen();
		void setLen(size_t len);

		ISO8583Bits getID();

		std::string getName(){return name;};

	private:
		ISO8583Bits id;
		ISO8583FieldEncoding encoding;
		size_t len;
		std::string name;
	};
};
#endif

