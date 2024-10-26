#pragma once
#include<pch.h>

class SCPSListItem;
class SCPSDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    SCPSDelegate(QObject* parent=nullptr);
    virtual ~SCPSDelegate() = default;

    virtual QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    virtual void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};
