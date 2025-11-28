/*
 * ItemBinModel.h
 *
 *  Created on: 13 oct. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_MODEL_STANDARDBINITEM_H_
#define SRC_MODEL_STANDARDBINITEM_H_
#include <string>
#include <cstring>

class StandardBinItem {
	public:

	typedef enum  {	TEXT = 0,
					NUMERIC,
					PASSWORD,
					PIN,
					MASKED,
					SELECT,
					RANGE}  VALUE_TYPE;
	 /*
	 * @param binLo
	 * @param binHi
	 * @param issuer
	 */
		StandardBinItem(std::string binLo = "", std::string binHi = "", std::string issuer = "") :
				binLo(binLo), binHi(binHi), issuer(issuer) {
		}

		std::string binLo;
		std::string binHi;
		std::string issuer;
};

#endif /* SRC_MODEL_STANDARDBINITEM_H_ */
