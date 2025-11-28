/*
 * cutil.cpp
 *
 *  Created on: 19/7/2017
 *      Author: RaudiS1
 */

#include "cutil.h"
#include <assert.h>
#include <cstring>

#include <fstream>

#include "html/gui.h"

using namespace std;
using namespace vfigui;

static bool hex2binCh(char in, uint8_t * out)
{
    if(in >= 0x30 && in <= 0x39)
    {
        *out = in - 0x30;
    }
    else if(in >= 'A' && in <= 'F')
    {
        *out = in - 'A' + 10;
    }
    else if(in >= 'a' && in <= 'f')
    {
        *out = in - 'a' + 10;
    }
    else
    {
        return false;
    }
    return true;
}

int convDsp2hex(const char *dsp, size_t dsp_len, char *hex, const size_t max_hex_len)
{
  if (!dsp || !hex || dsp == hex || dsp_len == 0) return -1;
  if (dsp_len % 2) --dsp_len; // skip one byte
  dsp_len >>= 1;

  int i;
  unsigned char t1=0, t2=0;
  int end = (dsp_len>max_hex_len)?(max_hex_len):(dsp_len);
  for(i = 0; i < end; i++)
  {
    if ( !hex2binCh( *dsp, &t1 ) )
         return i;
    if ( !hex2binCh( *(dsp+1), &t2 ) )
         return i;
    hex[i] = (char)((t1<<4)|t2);
    dsp += 2;
  }
  return end;
}

std::vector<uint8_t> hex2bin(const std::string& hex)
{
    std::vector<uint8_t> bin(hex.length() / 2);
    const char * pos = hex.c_str();
    uint8_t t_out = 0;

    for(size_t i = 0; i < hex.size(); i += 2)
    {
        if(!hex2binCh(*pos, & t_out))
        {
            return bin;
        }
        bin[i / 2] = t_out * 16;
        if(!hex2binCh(*(pos + 1), & t_out))
        {
            return bin;
        }
        bin[i / 2] += t_out;
        pos += 2;
    }

    return bin;
}

std::string bin2hex(const std::vector<uint8_t> & data)
{
    const int chars_per_byte = sizeof("FF") - sizeof('\0');
    std::vector<char> tmp_buff(data.size() * chars_per_byte);

    for(size_t i = 0; i < data.size(); i++)
    {
        sprintf(& tmp_buff[i * chars_per_byte], "%02X", data[i]);
    }
    return std::string(tmp_buff.begin(), tmp_buff.end());
}

std::string bin2hex_array(const uint8_t* data, size_t size)
{
    const int chars_per_byte = sizeof("FF") - sizeof('\0');
    std::vector<char> tmp_buff(size * chars_per_byte);

    for(size_t i = 0; i < size; i++)
    {
        sprintf(& tmp_buff[i * chars_per_byte], "%02X", data[i]);
    }
    return std::string(tmp_buff.begin(), tmp_buff.end());
}

static bool bcd2binCh(char in, uint8_t * out)
{
    if(in >= 0x30 && in <= 0x39)
    {
        *out = in - 0x30;
    }
    else
    {
        return false;
    }
    return true;
}

std::vector<uint8_t> bcd2bin(const std::string& bcd)
{
    std::vector<uint8_t> bin(bcd.length() / 2);
    const char * pos = bcd.c_str();
    uint8_t t_out = 0;

    for (size_t i = 0; i < bcd.size(); i += 2)
    {
        if (!bcd2binCh(*pos, & t_out))
        {
            return bin;
        }
        bin[i / 2] = t_out * 16;

        if (!bcd2binCh(*(pos + 1), & t_out))
        {
            return bin;
        }
        bin[i / 2] += t_out;

        pos += 2;
    }

    return bin;
}

void PrintLargeString(const std::string& data, int chars_per_line,
                              const char * indentation)
{
    assert(chars_per_line > 0);
    assert(indentation != NULL);

    for(size_t i = 0; i < data.length() / chars_per_line; i++)
    {
        std::string line = data.substr(i * chars_per_line, chars_per_line);
        printf("%s%s\n", indentation, line.c_str());
    }

    if(data.length() % chars_per_line)
    {
        const int full_lines = data.length() / chars_per_line;
        std::string line = data.substr(chars_per_line * full_lines);
        printf("%s%s\n", indentation, line.c_str());
    }
}

void PrintHexData(const uint8_t* data, int data_len,
                          int bytes_per_line, const char * indentation)
{
    assert(data != NULL);
    assert(data_len > 0);
    assert(bytes_per_line > 0);
    assert(indentation != NULL);

    const uint8_t * const end = data + data_len;
    while(data < end)
    {
        std::vector<char> str(bytes_per_line * 3 + 1);
        for(int i = 0; i < bytes_per_line && data < end; i++)
        {
            sprintf(& str[i * 3], "%02X ", *data++);
        }
        printf("%s%s\n", indentation, & str[0]);
    }
}


std::string fillwith(char character, unsigned int times){
	return std::string(character, 5);

}

