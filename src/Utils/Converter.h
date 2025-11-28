#ifndef SRC_CONVERTER_H_
#define SRC_CONVERTER_H_

#include <bitset>
#include <string>
#include <sstream>
#include <iomanip>
#include <locale>
#include <cmath>
class Converter
{
public:
	static std::bitset<8> HexToBit(unsigned char hex){
		return std::bitset<8>(hex);
	}

	static std::bitset<8> HexToBit(std::string hex){
		return std::bitset<8>(HexToDecimal(hex));
	}

	static unsigned char HexToAscii(unsigned char hex){
		std::stringstream stream;
		unsigned char ascii = hex;
		stream << std::hex << hex;
		stream >> ascii;
		stream.clear();
		return ascii;
	}

	static std::string HexToAscii(std::string hex){
		std::string ascii;
		ascii.reserve(hex.size() / 2);
		for (unsigned int i = 0; i < hex.size(); i += 2){
			ascii += static_cast<char>(HexToDecimal(hex.substr(i,2)));
		}
		return ascii;
	}

	static unsigned int HexToDecimal(std::string hex){
		unsigned int decimal;
		std::istringstream(hex) >> std::hex >> decimal;
		return decimal;
		}

	static std::string DecimalToHex(unsigned int decimal){
			std::stringstream stream;
			std::string hex;
			stream << std::setw(4) << std::setfill('0') << std::hex << decimal;
			hex += (char)HexToBit(stream.str().substr(0,2)).to_ulong();
			hex = ((unsigned short)(hex[0]) == 0) ? "" : hex;
			hex += (char)HexToBit(stream.str().substr(2,2)).to_ulong();
			return hex;
		}

	static unsigned char BitToHex(std::string bit){
			std::bitset<8> bin(bit);
			return bin.to_ulong();
		}

	static std::string AsciiToHex(std::string ascii){
		const std::size_t length = ascii.length();
		std::string hex(length * 2, ' ');
		static const std::string hex_char = "0123456789abcdef";

		for (size_t i = 0; i < length; ++i){
			hex[i<<1] = hex_char[(ascii[i] >> 4) & 0x0f];
			hex[(i<<1) + 1] = hex_char[ascii[i] & 0x0f];
		}
		return hex;
	}

	static unsigned short HexToBsd(unsigned char hex){
	    std::stringstream ss;
	    unsigned short bsd;
	    ss << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)hex;
	    std::istringstream(ss.str()) >> std::dec >> bsd;
	    ss.clear();
	    return bsd;
	}

		static int BCDToDecimal(unsigned char hex){
				return (((hex & 0xF0) >> 4) * 10) + (hex & 0x0F);
		}

		static unsigned char DecimalToBCD (int decimal){
		  return (((decimal / 10) << 4) | (decimal % 10));
		}

		static int BcdToDecimal(std::string ascii){
			std::stringstream stream;
			int bsd;
			for (unsigned int i = 0; i < ascii.size(); i ++){
				stream << std::hex << (int)ascii[i];
			}
			std::istringstream(stream.str()) >> std::dec >> bsd;
			return bsd;
		}

		static std::string DecimalToAscii(unsigned int decimal){
				std::stringstream stream;
				stream << std::dec << decimal;
				return stream.str();
		}

		static std::string DecimalToBcd (int decimal){
			 int bcd = 0;
			 int shift = 0;

			 while (decimal > 0) {
				 bcd |= (decimal % 10) << (shift++ << 2);
				decimal /= 10;
			 }
			 return DecimalToHex(bcd);
		}

       template <typename Type>
       static std::string NumberToString ( Type number ){
            std::ostringstream ss;
            ss << number;
            return ss.str();
         }

       static long long StrToLongInt( const char * str ){
    	   long long val = 0;
    	   std::stringstream(str) >> val;
           return val;
       }

       template <typename Type>
	   static Type StrToInt(std::string number) {
			Type value = 0;
			std::stringstream(number) >> value;
			return value;
		}

       struct my_numpunct : std::numpunct<char>{
       		char thousands_sep;
       		char decimal_point_sep;
       		my_numpunct(char thousands_sep = ',', char decimal_point_sep = '.'):thousands_sep(thousands_sep),decimal_point_sep(decimal_point_sep) {}
       		protected :
       		   virtual char do_thousands_sep() const { return thousands_sep ; }
       		   virtual char do_decimal_point() const { return decimal_point_sep ; }
       		   virtual std::string do_grouping() const { return "\03\03" ; }
       	};

       	static std::string formatToThousands(long double value, char thousands_sep = ',' ,char decimal_point_sep = '.' ,unsigned precision = 2){
       			std::stringstream st;
       			st.imbue( std::locale( st.getloc(), new my_numpunct(thousands_sep, decimal_point_sep) ) ) ;
       			int pow10Value = pow(10,precision);
       			st << std::fixed << std::setprecision(precision) << ((long long)value / pow10Value) + ((long long)value % pow10Value) / (double)(pow10Value);
       			return st.str();
       		}

		//TODO: Implement precision
	   static std::string formatAmount(std::string currCode, std::string amount) {
		std::string formattedAmount = amount;
		while(formattedAmount.size()<3) formattedAmount.insert((size_t)0, 3-formattedAmount.size(), '0');
		formattedAmount.insert(formattedAmount.size()-2, 1, '.');
		if(amount.size()>5) formattedAmount.insert(formattedAmount.size()-6, 1, ',');
		if(amount.size()>8) formattedAmount.insert(formattedAmount.size()-10, 1, ',');
		return currCode + " " + formattedAmount;
	   }

	   static int bitTLV( std::string tlvTag, int byte, int bit) {
			std::string tagByte;
			std::bitset<8> tagBitset;

			tagByte = tlvTag.substr(byte*2,2);
			tagBitset = Converter::HexToBit(tagByte);

			return tagBitset[bit];
	   }
};



#endif /* SRC_CONVERTER_H_ */
