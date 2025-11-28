#ifndef SRC_MODEL_ABSTRACTMODEL_H_
#define SRC_MODEL_ABSTRACTMODEL_H_
#include <Application/Context.h>
class AbstractModel{
public:
	virtual bool fill(core::Context* context) = 0;
	virtual bool save(core::Context* context) = 0;
};


#endif /* SRC_MODEL_ABSTRACTMODEL_H_ */
