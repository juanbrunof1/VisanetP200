#ifndef CORE_TMS_TMS_PROTOCOL_H_INCLUDED
#define CORE_TMS_TMS_PROTOCOL_H_INCLUDED

// c/c++ system headers --------------------------------------------------------------------------------
#include <vector>
#include <string>
// other libs headers ----------------------------------------------------------------------------------
#include <com/libcom.h>
// project headers -------------------------------------------------------------------------------------
#include "../Comms/CommWrapper.h"

namespace core {

typedef int (*ProgressNotifier_CB)(std::string fileName, unsigned char fileProgress, unsigned int currFileIdx, unsigned int filesCount);

class TMSProtocol {
	public:
		typedef enum  	{	SUCCESS=0,
							FAILURE=1,
							TIMEOUT=2}  TMS_PROT_RESULT;

		void setParams(CommWrapper* commObject, std::string TPDU, std::string TID, size_t blockSize);
		void addIgnoredFile(std::string fileName);
		TMS_PROT_RESULT run(ProgressNotifier_CB cb);
	private:
		struct STR_FILE_INFO {
			std::string fullName;
			std::string shortName;
			size_t size;
		};

		TMS_PROT_RESULT requestFile(STR_FILE_INFO* fileInfo);
		TMS_PROT_RESULT closeSession();
		CommWrapper* commObject;
		std::string TPDU;
		std::string TID;
		size_t blockSize;
		bool parseManifest();
		std::vector <STR_FILE_INFO*> filesList;
		ProgressNotifier_CB progressNotifier_CB;
		int currentFileIdx;

		std::vector <std::string> ignoredFiles;


};

}

#endif
