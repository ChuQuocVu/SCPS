#include<ListView/Delegate/SCPSListItem.h>
#include<Common/SCPSDef.h>

SCPSListItem::SCPSListItem(QWidget *parent, WidgetBase *_ref, const std::string &_id) :
    SCPSFrame(parent, _ref, _id)
{
    connect(this, &SCPSListItem::focusChanged, this, &SCPSListItem::onFocusChanged);
    m_type = ecWidgetType::ListItem;
}

bool SCPSListItem::onInitialize(const std::string& _inputStr)
{
    // Load CSS Map from CSS File
    this->loadCSSMap(_inputStr);

    // Set main format from CSS Style
    this->initMainFormat();

    // Move widget to correct location
    this->setPosition(m_mainFormat.mTopPadding, m_mainFormat.mLeftPadding, m_mainFormat.mBottomPadding, m_mainFormat.mRightPadding);

    // Make StyleSheet
    if (!this->makeStyleSheet())
    {
        return false;
    }

    // Activate StyleSheet
    this->activateStyleSheet();

    if (!this->makeChildList(m_cssMap))
    {
        qDebug() << "Failed to create child list of Frame: " << m_id.c_str();
        return false;
    }

    if (!this->initChilds())
    {
        qDebug() << "Failed to init child list of Frame: " << m_id.c_str();
        return false;
    }

    return true;
}

void SCPSListItem::onUpdate()
{

}

void SCPSListItem::onFinalize()
{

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

