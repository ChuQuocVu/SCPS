#include<ListView/Delegate/SCPSDelegate.h>
#include<ListView/Delegate/SCPSListItem.h>

SCPSDelegate::SCPSDelegate(QObject *parent) :
    QStyledItemDelegate(parent)
{

}

QSize SCPSDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QSize size = QSize();
    if(index.isValid())
    {
        SCPSListItem* pItem = index.data(Qt::UserRole).value<SCPSListItem*>();

        if(pItem)
        {
            size = pItem->size();
        }
        else
        {
            size = QStyledItemDelegate::sizeHint(option, index);
        }
    }
    else
    {
        size = QStyledItemDelegate::sizeHint(option, index);
    }

    return size;
}

void SCPSDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    // Do nothing. In order to hide actual delegate of QListView!
}
