#ifndef SRC_OPENDIR_H_
#define SRC_OPENDIR_H_
#include <sys/types.h>
#include <dirent.h>
#include <list>
#include <string>
#include <fstream>
#include <log/liblog.h>

class OpenDir{

public:

	static bool ends_with(std::string const & value, std::string const & ending){
		if (ending.size() > value.size()) return false;
		return std::equal(ending.rbegin(), ending.rend(), value.rbegin());
	}

	static void read_directory(const std::string& name,const std::string& format, std::list<std::string>& v, const bool& fullPath = true){
		DIR* dirp = opendir(name.c_str());
		struct dirent * dp;
		while ((dp = readdir(dirp)) != NULL) {
			if(ends_with(dp->d_name, format)){
				v.push_back( fullPath ? name + "/" + std::string(dp->d_name) : dp->d_name);
			}
		}
		closedir(dirp);
	}

	static bool copy_file( const std::string& src_file, const std::string& dst_file )
		{
		LOGF_TRACE("    Opening file: %s",src_file.c_str());
		LOGF_TRACE("for copying here: %s",dst_file.c_str());
		std::ifstream src( src_file.c_str(), std::ios::in | std::ios::binary );
		if(src.good())
			{
			std::ofstream dst( dst_file.c_str(), std::ios::out | std::ios::binary );
			if(dst.good())
				{
				dst << src.rdbuf();
				dst.close();
				src.close();
				return true;
				}
			dst.close();
			src.close();
			LOGF_TRACE("destination file error");
			return false;
			}
		src.close();
		LOGF_TRACE("source file error");
		return false;
		}

	static bool fileExists(const std::string& fileName) {
		std::ifstream src(fileName.c_str(), std::ios::in | std::ios::binary );
		if(src.good()) {
			src.close();
			return true;
		}
		return false;
	}
};


#endif /* SRC_UTIL_H_ */
