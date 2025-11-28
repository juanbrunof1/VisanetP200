#ifndef SRC_MODEL_CFGTABLEBINMODEL_H_
#define SRC_MODEL_CFGTABLEBINMODEL_H_
#include "StandardBinModel.h"

class CFGTableBinModel : public StandardBinModel{
	public:
		bool fill(core::Context* context);
		bool save(core::Context* context);
};

#endif /* SRC_MODEL_CFGTABLEBINMODEL_H_ */
