#include<Component/SCPSFrame.h>
#include<Interface/WidgetBase.h>
#include<Event/SCPSEventHandler.h>
#include<Event/MethodEvent.h>
#include<Common/SCPSEnumDeclare.h>

SCPSFrame::SCPSFrame(QWidget *_parent, WidgetBase *_ref, const std::string &_id) :
    QFrame(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::Frame;
}

bool SCPSFrame::onInitialize(const std::string & _inputStr)
{
    // Load CSS Map from CSS File
    this->loadCSSMap(_inputStr);

    // Set main format from CSS Style
    this->initMainFormat();

    // Move widget to correct location
    this->setPosition(m_mainFormat.mTopPadding, m_mainFormat.mLeftPadding, m_mainFormat.mBottomPadding, m_mainFormat.mRightPadding);

    //Set Z-Oder
    this->setZOder(m_mainFormat.mZ_Oder);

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

    this->setVisible(m_mainFormat.mVisible);

    return true;
}

void SCPSFrame::onUpdate()
{

}

void SCPSFrame::onFinalize()
{
    for (auto child : m_childs)
    {
        child->onFinalize();
        SCPS_FREE_MEMORY(child)
    }
}

void SCPSFrame::mousePressEvent(QMouseEvent *e)
{
    // Only handle mouse click at SCPSLabel when it is clickable
    if (m_mainFormat.mClickable)
    {
        ecMethodId methodId = SCPSEnumDeclare::getInstance()->convertToMethodId(m_id);

        if (methodId != ecMethodId::None && methodId != ecMethodId::MAX)
        {
            // Sent event to EventHandler
            SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new MethodEvent(methodId, this));
        }
        else
        {
            LOG_WARNING("This Frame does not support MethodId yet!");
        }
    }

    QFrame::mousePressEvent(e);
}
