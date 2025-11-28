/*
 * TreeItemModel.h
 *
 *  Created on: 29 nov. 2017
 *      Author: RaudiS1
 */

#ifndef SRC_MODEL_TREEITEMMODEL_H_
#define SRC_MODEL_TREEITEMMODEL_H_
#include "StandardItem.h"
class TreeItemModel : public StandardItem{
public:
	TreeItemModel();
	virtual ~TreeItemModel();
};





/*
class TreeModel : public QAbstractItemModel
{
    Q_OBJECT

public:
    explicit TreeModel(const QString &data, QObject *parent = 0);
    ~TreeModel();

    QVariant data(const QModelIndex &index, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    QModelIndex index(int row, int column,
                      const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

private:
    void setupModelData(const QStringList &lines, TreeItem *parent);

    TreeItem *rootItem;
};
*/

#endif /* SRC_MODEL_TREEITEMMODEL_H_ */
