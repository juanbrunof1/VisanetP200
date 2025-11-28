#ifndef SRC_UTILS_STRING_H_
#define SRC_UTILS_STRING_H_
#include <string>
#include <vector>
#include <algorithm>

/**
 @brief Class For Extend STD String Capabilities
 @author RaudiS1@verifone.com
 @date 31/11/2017
 */


class String {
public:
	static std::vector<std::string> split(const std::string &text, char separator)
	{
		std::vector<std::string> result;
		std::size_t cPos = 0 ;
		std::size_t nPos ;
		// search for separator and extract substring
		while((nPos = text.find(separator,cPos)) != std::string::npos)
		{
			int subStrLen = nPos - cPos ;
			std::string subStr = text.substr(cPos, subStrLen);
			result.push_back(subStr) ;
			cPos = nPos+1 ;
		}

		std::string subStr = text.substr(cPos);
		result.push_back(subStr) ;
		return result;
	}

	static std::string trim(const std::string& text)
	{
		std::size_t first = text.find_first_not_of(' ');
	    if (std::string::npos == first)
	    {
	        return "\n";
	    }
	    std::size_t last = text.find_last_not_of(' ');
	    return text.substr(first, (last - first + 1));
	}

	static bool hasOnlySpaces(const std::string& text) {
		   return !text.empty() && std::count(text.begin(), text.end(), ' ') == text.size();
		}
};

#endif /* SRC_UTILS_STRING_H_ */
