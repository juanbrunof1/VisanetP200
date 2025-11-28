#ifndef SRC_UTILS_CUTIL_H_
#define SRC_UTILS_CUTIL_H_

//jbf tempo#include "svc.h"
#include "svc.h"  // pgc 
#include <vector>
#include <stdio.h>
#include <sys/types.h>
#include <string>
#include <stdint.h>


int convDsp2hex(const char *dsp, size_t dsp_len, char *hex, const size_t max_hex_len);
std::vector<uint8_t> hex2bin(const std::string& hex);
std::string bin2hex(const std::vector<uint8_t>& data);
std::string bin2hex_array(const uint8_t* data, size_t size);
std::vector<uint8_t> bcd2bin(const std::string& bcd);

void PrintLargeString (const std::string & data, int chars_per_line, const char * indentation = "");
void PrintHexData(const uint8_t * data, int data_len, int bytes_per_line, const char * indentation);


#endif /* SRC_UTILS_CUTIL_H_ */
