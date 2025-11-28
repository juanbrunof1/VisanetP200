#ifndef SRC_MODEL_STANDARDMODEL_H_
#define SRC_MODEL_STANDARDMODEL_H_
#include <vector>
#include "AbstractModel.h"
#include "StandardItem.h"

class StandardModel : public AbstractModel{
public:
	StandardModel();
	virtual ~StandardModel();
	unsigned int getRowCount() const;
	void addRow(const StandardItem& item);
	void updateRow(int index, const StandardItem& item);
	StandardItem getRow(int index) const;

protected:
	std::vector<StandardItem> items;
};

#endif /* SRC_MODEL_STANDARDMODEL_H_ */
