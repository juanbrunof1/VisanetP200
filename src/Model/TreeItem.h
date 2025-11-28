#ifndef SRC_MODEL_TREEITEM_H_
#define SRC_MODEL_TREEITEM_H_
#include "StandardItem.h"
#include <vector>

class TreeItem : public StandardItem
{
public:
    explicit TreeItem(const  std::vector<TreeItem*> childItems, TreeItem *parentItem = 0);
    ~TreeItem();
    void appendChild(TreeItem *child);
    TreeItem *child(int row);
    int childCount() const;
    TreeItem *parentItem();

private:
    std::vector<TreeItem*> m_childItems;
    TreeItem *m_parentItem;
};

#endif /* SRC_MODEL_TREEITEM_H_ */
