#include<Component/SCPSScene.h>
#include<Event/SCPSEventHandler.h>
#include<Event/NotifyEvent.h>
#include<Common/SCPSShareData.h>

SCPSScene::SCPSScene(QWidget *_parent, WidgetBase *_ref, const std::string &_id) :
    QWidget(_parent),
    WidgetBase(_ref, _id),
    SCPSEventReceiver(ecReceiverId::Scene)
{
    m_type = ecWidgetType::Scene;
}

bool SCPSScene::onInitialize(const std::string & _inputStr)
{
    // Register Scene to EventHandler
    SCPSEventHandler::getInstance()->addReceiver(this);

    // Load CSS Map from CSS File
    this->loadCSSMap(readContentFromFile(_inputStr).toStdString());

    // Set main format from CSS Style
    this->setMainFormat();
    m_mainFormat.mFigmaHeigh = WINDOW_HEIGHT;
    m_mainFormat.mFigmaWidth = WINDOW_WIDTH;

#ifdef WINDOW_RUNNING
    this->setFixedSize(WINDOW_WIDTH, WINDOW_HEIGHT);
#else
    // With Scene, it must be fit to actual screen of device
    this->fitToScreen();
#endif

    if (!this->makeChildList(m_cssMap))
    {
        qDebug() << "Failed to create child list of Scene: " << m_id.c_str();
        return false;
    }

    if (!this->initChilds())
    {
        qDebug() << "Failed to init child list of Scene: " << m_id.c_str();
        return false;
    }

    return true;
}

void SCPSScene::onUpdate()
{

}

void SCPSScene::onFinalize()
{
    for (auto child : m_childs)
    {
        child->onFinalize();
        SCPS_FREE_MEMORY(child)
    }
}

void SCPSScene::dispatchEvent(EventBase* _event)
{
    if (!_event || ecEventType::None == _event->getType())
    {
        LOG_ERROR("Event is invalid");
        return;
    }

    switch (_event->getType())
    {
    case ecEventType::Notify:
    {
        NotifyEvent* pEvent = dynamic_cast<NotifyEvent*>(_event);
        if (pEvent)
        {
        }
        break;
    }
    default:
        break;
    }
}

bool SCPSScene::processNotifyEvent(const ecNotifyType& _notifyType, const ecSCPSScene& _sceneId)
{
    if (_notifyType == ecNotifyType::None || _notifyType == ecNotifyType::MAX)
    {
        LOG_ERROR("-- SCPSScene::processNotifyEvent -- Invalid ecNotifyType!");
        return false;
    }

    if (_sceneId == ecSCPSScene::None || _sceneId == ecSCPSScene::MAX)
    {
        LOG_ERROR("-- SCPSScene::processNotifyEvent -- Invalid ecSCPSScene!");
        return false;
    }

    switch (_notifyType)
    {
    case ecNotifyType::Notify_Invalid_Information:
    {
        int invalidBitMask = SharedData::getInstance()->getInvalidBitMask(_sceneId);
        switch (_sceneId)
        {
        case ecSCPSScene::SCPSSignUp:
        {
            if (invalidBitMask & BIT(TEXTFILED_SIGNUP_PHONE_NUMBER))
            {
                // Process for invalid SignUp PhoneNumber 
            }
            else if (invalidBitMask & BIT(TEXTFILED_SIGNUP_PASSWORD))
            {
                // Process for invalid SignUp Password 
            }
            else if (invalidBitMask & BIT(TEXTFILED_SIGNUP_CONFIRM_PASSWORD))
            {
                // Process for invalid SignUp Confirm Password 
            }
            else if (invalidBitMask & BIT(TEXTFILED_SIGNUP_FULL_NAME))
            {
                // Process for invalid SignUp Full Name 
            }
            else
            {
                // No action
            }
            break;
        }
        default:
            break;
        }
        break;
    }
    default:
        break;
    }
}
