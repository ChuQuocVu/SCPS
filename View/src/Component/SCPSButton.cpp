#include <Component/SCPSButton.h>
#include <Interface/WidgetBase.h>
#include <Event/SCPSEventHandler.h>
#include <Common/SCPSEnumDeclare.h>
#include <Event/MethodEvent.h>

SCPSButton::SCPSButton(QWidget *_parent, WidgetBase *_ref, const std::string &_id) : QPushButton(_parent),
                                                                                     WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::Button;
}

bool SCPSButton::onInitialize(const std::string &_inputStr)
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

    this->setText(QString(m_mainFormat.mContentButton.c_str()));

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

void SCPSButton::onUpdate()
{
}

void SCPSButton::onFinalize()
{
    for (auto child : m_childs)
    {
        child->onFinalize();
        SCPS_FREE_MEMORY(child)
    }
}

void SCPSButton::mousePressEvent(QMouseEvent *e)
{
    ecMethodId methodId = SCPSEnumDeclare::getInstance()->convertToMethodId(m_id);

    if (methodId != ecMethodId::None && methodId != ecMethodId::MAX)
    {
        // Sent event to EventHandler
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new MethodEvent(methodId, this));
    }
    else
    {
        LOG_WARNING("This Button does not support MethodId yet!");
    }

    QPushButton::mousePressEvent(e);
}

void SCPSButton::setBackground(const std::string& _prePath, const std::string& _currentPath)
{
    std::string style = this->styleSheet().toStdString();
    CommonFunc::replaceSubString(style, _prePath, _currentPath);
    this->setStyleSheet(style.c_str());
}

void SCPSButton::changeState()
{
    QList<stParkingSpotInfo> parkingInfo = SharedData::getInstance()->getParkingSpotInfo();
    std::string prePath = "";
    std::string currentPath = "";
    for (auto info : parkingInfo)
    {
        if (info.mParkingSpotID.compare(this->text().toStdString().substr(1)) == 0)
        {
            prePath = info.getStateColor(info.mPreState);
            currentPath = info.getStateColor(info.mState);
            this->setBackground(prePath, currentPath);
        }
    }
}
