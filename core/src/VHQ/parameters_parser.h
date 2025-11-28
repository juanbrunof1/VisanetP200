#pragma once

#include <string>
#include <vector>
#include <expat/expat.h>

#include "app_cfg.h"

using namespace std;

class parameters_parser {
public:
	parameters_parser(const string paramFilePath);
	~parameters_parser();

	static void startElement(void *data, const char *element, const char **attribute);
	static void endElement(void *data, const char *el);

	/* Parse xml file and save each and every element into database*/
	bool init();
	bool processData();

	app_cfg GetData();
private:
	XML_Parser parser;
	FILE *fp;

	std::string paramFilePath;

	// temporary storage for parsing results before it is sent to DB
	struct Scv {
		string section;
		string column;
		string value;
	};
	typedef vector<struct Scv> ScvVec;
	static ScvVec parseResults;
	static vector<string> split(const string& str, const string& delim);

	app_cfg dataMgr;
};

