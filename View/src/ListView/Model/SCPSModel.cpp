#include<ListView/Model/SCPSModel.h>
#include<Interface/WidgetBase.h>
#include<ListView/Delegate/SCPSListItem.h>

SCPSModel::SCPSModel(QObject *parent) :
    QAbstractListModel(parent)
{

}

SCPSModel::~SCPSModel()
{
    SCPS_FREE_MEMORY_ARR(m_items)
}

int SCPSModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_items.size();
}

QVariant SCPSModel::data(const QModelIndex &index, int role) const
{
    QVariant result = QVariant();

    if(!index.isValid())
    {
        LOG_ERROR("Index is invalid!");
    }
    else
    {
        // Get item at specific index
        SCPSListItem* pItem = m_items.at(index.row());

        switch (role) {
        case Qt::UserRole:
        {
            result = QVariant::fromValue(pItem);
            break;
        }
        default:
            break;
        }
    }

    return result;
}

QList<SCPSListItem*>* SCPSModel::getItemList()
{
    return &m_items;
}
