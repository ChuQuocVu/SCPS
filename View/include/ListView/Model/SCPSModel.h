#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

class SCPSListItem;
class SCPSModel : public QAbstractListModel
{
    Q_OBJECT
public:
    SCPSModel(QObject* parent = nullptr);
    virtual ~SCPSModel();

    virtual QVariant data(const QModelIndex &index, int role) const override;
    virtual int rowCount(const QModelIndex &parent) const override;

    QList<SCPSListItem*>* getItemList();

private:
    QList<SCPSListItem*> m_items;
};
