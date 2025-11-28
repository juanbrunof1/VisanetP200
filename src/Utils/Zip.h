/*
 * Zip.h
 *
 *  Created on: 1/8/2017
 *      Author: RaudiS1
 */

#ifndef SRC_UTILS_ZIP_H_
#define SRC_UTILS_ZIP_H_

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <zlib.h>
#define CHUNK 16384

/**
 @brief Class For Compress/UnCompress String
 @author RaudiS1@verifone.com
 @date 01/08/2017
 */

class Zip{
public:
	static std::string decompress_string(const std::string& str)
	{
		z_stream zs;                        // z_stream is zlib's control structure
		memset(&zs, 0, sizeof(zs));

		inflateInit(&zs);

		zs.next_in = (Bytef*)str.data();
		zs.avail_in = str.size();

		int ret;
		char outbuffer[32768];
		std::string outstring;

		// get the decompressed bytes blockwise using repeated calls to inflate
		do {
			zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
			zs.avail_out = sizeof(outbuffer);

			ret = inflate(&zs, 0);

			if (outstring.size() < zs.total_out) {
				outstring.append(outbuffer,
						zs.total_out - outstring.size());
			}

		} while (ret == Z_OK);

		inflateEnd(&zs);

		return outstring;
	}

	static std::string compress_string(const std::string& str,
			int compressionlevel = Z_BEST_COMPRESSION)
	{
		z_stream zs;                        // z_stream is zlib's control structure
		memset(&zs, 0, sizeof(zs));

		deflateInit(&zs, compressionlevel);

		zs.next_in = (Bytef*)str.data();
		zs.avail_in = str.size();           // set the z_stream's input

		int ret;
		char outbuffer[32768];
		std::string outstring;

		// retrieve the compressed bytes blockwise
		do {
			zs.next_out = reinterpret_cast<Bytef*>(outbuffer);
			zs.avail_out = sizeof(outbuffer);

			ret = deflate(&zs, Z_FINISH);

			if (outstring.size() < zs.total_out) {
				// append the block to the output string
				outstring.append(outbuffer,
						zs.total_out - outstring.size());
			}
		} while (ret == Z_OK);

		deflateEnd(&zs);

		return outstring;
	}
};



#endif /* SRC_UTILS_ZIP_H_ */
