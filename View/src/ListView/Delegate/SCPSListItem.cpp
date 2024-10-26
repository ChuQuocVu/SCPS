#include<ListView/Delegate/SCPSListItem.h>
#include<Common/SCPSDef.h>

SCPSListItem::SCPSListItem(QWidget *parent, WidgetBase *_ref, const std::string &_id) :
    SCPSFrame(parent, _ref, _id)
{
    connect(this, &SCPSListItem::focusChanged, this, &SCPSListItem::onFocusChanged);
}

void SCPSListItem::setFocus(const bool& _focus)
{
    if (m_bIsFocus != _focus)
    {
        m_bIsFocus = _focus;
        emit focusChanged();
    }
}

void SCPSListItem::onFocusChanged()
{
    // Update styleSheet of Item...
}
