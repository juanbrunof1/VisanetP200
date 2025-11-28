#ifndef SRC_MODEL_STANDARDBINMODEL_H_
#define SRC_MODEL_STANDARDBINMODEL_H_
#include <vector>
#include "AbstractModel.h"
#include "StandardBinItem.h"

class StandardBinModel : public AbstractModel{
public:
	StandardBinModel();
	virtual ~StandardBinModel();
	unsigned int getRowCount() const;
	void addRow(const StandardBinItem& item);
	void updateRow(int index, const StandardBinItem& item);
	void deleteRow(int index);
	StandardBinItem getRow(int index) const;

protected:
	std::vector<StandardBinItem> items;
};

#endif /* SRC_MODEL_STANDARDBINMODEL_H_ */
