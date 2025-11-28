#include <sstream>
#include <map>
#include <stdio.h>
#include <sstream>
#include <cstdlib>

#include "parameters_parser.h"
#include "app_cfg.h"

#ifdef _VRXEVO
	//#include <libpml/pml_port.h>
	#include <string2.h>
#else
	#include <string.h>
#endif

using namespace std;

// currently parsed row is mapped, so it can be inserted to db in one
// transaction
std::map<std::string, std::string> parsedTableRow;

const int bufferSize = 1000;
bool inDataSection = false;


parameters_parser::ScvVec parameters_parser::parseResults;

parameters_parser::parameters_parser(const std::string paramFilePath) : paramFilePath(paramFilePath) {
}

parameters_parser::~parameters_parser() {
	XML_ParserFree( parser );
	if(fp != 0) {
		fclose(fp);
		fp = 0;
	}
}

bool parameters_parser::processData() {
	bool result = true;
	XML_Bool isEOF = XML_FALSE;
	char* buffer = static_cast<char*>(malloc(bufferSize));

	printf("Parameter file path in tms param parser: %s\n", paramFilePath.c_str());
	fp = fopen(paramFilePath.c_str(), "r");
	if (!fp) {
		printf("Unable to open file %s\n", paramFilePath.c_str());
		result = false;
	} else {
		// create parser object and set handlers
		parser = XML_ParserCreate(NULL);
		XML_SetElementHandler(parser, startElement, endElement);
		XML_SetUserData(parser, this);
	}

	while (!isEOF && result) {
		memset(buffer, 0, bufferSize);
		int nLength = fread(buffer, 1, bufferSize, fp);

		printf("fread returned %d.", nLength);

		if (!nLength) {
			isEOF = XML_TRUE;
		}

		if (XML_Parse(parser, buffer, nLength, isEOF) == XML_STATUS_ERROR) {
			printf("Error: %s\n", XML_ErrorString(XML_GetErrorCode(parser)));
			result = false;
			break;
		}
		if ( nLength < 0 ) {
			result = false;
			break;
		}
		// process a batch of XML parse results
		for ( ScvVec::const_iterator it = parseResults.begin(); it != parseResults.end(); ++it ) {
			std::vector <std::string> auxComponents;
			auxComponents = split(it->section, ".");
			int idx;
			std::stringstream ss(auxComponents[1]);
			ss >> idx;
			dataMgr.AddData(auxComponents[0], idx, it->column, it->value);
		}
		parseResults.clear();   // clear already processed batch
	}

	free( buffer );

	return result;
}

void parameters_parser::startElement(void *data, const char *element, const char **attribute) {
	if ( !strcmp(element, "data") ) {
		inDataSection = true;
		return;
	}
	if ( inDataSection && !strcmp(element, "Tag") ) {
		std::string section, column, value = "";
		for ( int i = 0; attribute[i]; i += 2 ) { // attributes come in key/value pairs, hence '+=2'
			if ( !strcmp(attribute[i], "Name") ) {
				// use last two tokens i.e. flatten XML's section structure to match DB design
				// e.g. 'Merchant.1/Acquirer.1/Issuer.1/column_name' becomes 'Issuer.1/column_name'
				std::vector <std::string> fields;
				fields = split(attribute[i + 1], "/");
				section = fields[fields.size() - 2];
				column = fields[fields.size() - 1];
			} else if ( !strcmp(attribute[i], "Value") ) {
				value = attribute[i + 1];
			}
		}
		if ( !section.empty() && !column.empty() ) {
			Scv scv = { section, column, value };
			parseResults.push_back( scv );
		}
	}
}

void parameters_parser::endElement(void *data, const char *element) {
	if ( !strcmp(element, "data") ) {
		inDataSection = false;
	}
}

app_cfg parameters_parser::GetData() {
	return dataMgr;
}

vector<string> parameters_parser::split(const string& str, const string& delim)
{
	vector<string> tokens;
	size_t prev = 0, pos = 0;
	do
	{
		pos = str.find(delim, prev);
		if (pos == string::npos) pos = str.length();
		string token = str.substr(prev, pos-prev);
		if (!token.empty()) tokens.push_back(token);
		prev = pos + delim.length();
	}
	while (pos < str.length() && prev < str.length());

	return tokens;
}
