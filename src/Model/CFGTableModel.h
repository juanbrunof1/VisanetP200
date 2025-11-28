#ifndef SRC_MODEL_CFGTABLEMODEL_H_
#define SRC_MODEL_CFGTABLEMODEL_H_
#include "StandardModel.h"

class CFGTableModel : public StandardModel{
	public:
		bool fill(core::Context* context);
		bool save(core::Context* context);
};

#endif /* SRC_MODEL_CFGTABLEMODEL_H_ */
