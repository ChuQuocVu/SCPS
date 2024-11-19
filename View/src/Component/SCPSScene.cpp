#include<Component/SCPSScene.h>
#include<Component/SCPSTextField.h>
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
    this->initMainFormat();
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
            auto iter = g_vSCPSSceneList.find(pEvent->m_sceneId);
            if (m_id.compare((*iter).second) != 0)
            {
                return;
            }
            this->processNotifyEvent(pEvent->m_notifyType, pEvent->m_sceneId);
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

    bool bRtn = true;
    switch (_notifyType)
    {
    case ecNotifyType::Notify_Invalid_Information:
    {
        int invalidBitMask = SharedData::getInstance()->getInvalidBitMask(_sceneId);
        // If signup invalid bitmask was set -> Check what fied is invalid
        if (invalidBitMask)
        {
            switch (_sceneId)
            {
            case ecSCPSScene::SCPSSignUp:
            {
                // Create WidgetBase pointer that handle all child widgets get from SignUp Scene
                WidgetBase* pWidget = nullptr;
                bool bWrongPass = false;
                bool bMissingInfo = false;
                for (int i = eSignUpInvalid::TEXTFILED_SIGNUP_PHONE_NUMBER; i < eSignUpInvalid::MAX; i++)
                {
                    if (invalidBitMask & BIT(i))
                    {
                        bWrongPass = (i == eSignUpInvalid::TEXTFILED_SIGNUP_CONFIRM_PASSWORD);
                        bMissingInfo = (i != eSignUpInvalid::TEXTFILED_SIGNUP_CONFIRM_PASSWORD); 
                        std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                        if (sWidgetId.compare("") != 0)
                        {
                            // Get Child by sWidgetId
                            pWidget = this->getChild(sWidgetId);
                            // If child widget is exist
                            if (pWidget)
                            {
                                // Update style for invalid textfield, but do not modify origin style in m_mainFormat.mStyle
                                stFormat mainFormat = pWidget->getMainFormat();
                                std::string qssStyle = mainFormat.mStyle.toStdString();
                                CommonFunc::replaceSubString(qssStyle, COLOR_TEXTFILED_DEFAULT, COLOR_INVALID);
                                pWidget->activateStyleSheet(qssStyle);
                            }
                            else
                            {
                                LOG_ERROR("Pointer handle SignUp PhoneNumber TextField is NULL or Invalid!");
                                bRtn = false;
                            }
                        }
                        else
                        {
                            LOG_ERROR("WidgetId is Empty or Invalid!");
                            bRtn = false;
                        }
                    }
                }

                pWidget = nullptr;
                if (bMissingInfo)
                {
                    pWidget = getChild(ID_SIGNUP_LABEL_MISSING_INFORMATION);
                }
                else if (bWrongPass)
                {
                    pWidget = getChild(ID_SIGNUP_LABEL_PASSWORD_NOT_MATCH);
                }
                else
                {
                    // No action
                }

                if (pWidget)
                {
                    pWidget->toWidgetInterface()->setVisible(true);
                }
                break;
            }
            default:
                break;
            }
        }
        else
        {
            LOG_WARNING("Invalid BitMask is not set!");
            bRtn = false;
        }
        break;
    }
    case ecNotifyType::Notify_Valid_Information:
    {
        switch (_sceneId)
        {
        case ecSCPSScene::SCPSSignUp:
        {
            WidgetBase* pWidget = nullptr;
            // Set all textfield border to normal if all information is valid
            for (int i = eSignUpInvalid::TEXTFILED_SIGNUP_PHONE_NUMBER; i < eSignUpInvalid::MAX; i++)
            {
                std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                if (sWidgetId.compare("") != 0)
                {
                    // Get Child by sWidgetId
                    pWidget = this->getChild(sWidgetId);
                    // If child widget is exist
                    if (pWidget)
                    {
                        // Update style for invalid textfield, but do not modify origin style in m_mainFormat.mStyle
                        stFormat mainFormat = pWidget->getMainFormat();
                        std::string qssStyle = mainFormat.mStyle.toStdString();
                        CommonFunc::replaceSubString(qssStyle, COLOR_INVALID, COLOR_TEXTFILED_DEFAULT);
                        pWidget->activateStyleSheet(qssStyle);
                    }
                    else
                    {
                        LOG_ERROR("Pointer handle SignUp PhoneNumber TextField is NULL or Invalid!");
                        bRtn = false;
                    }
                }
                else
                {
                    LOG_ERROR("WidgetId is Empty or Invalid!");
                    bRtn = false;
                }

                // Hide all warning lable if all textfield is valid
                pWidget = getChild(ID_SIGNUP_LABEL_MISSING_INFORMATION);
                pWidget->toWidgetInterface()->setVisible(false);
                pWidget = getChild(ID_SIGNUP_LABEL_PASSWORD_NOT_MATCH);
                pWidget->toWidgetInterface()->setVisible(false);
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

    return bRtn;
}

std::string SCPSScene::getChildIdByBitMaskIndex(const ecSCPSScene& _sceneId, const int& _bitMaskIdx)
{
    std::string sWidgetId = "";
    switch (_sceneId)
    {
    case ecSCPSScene::SCPSSignUp:
        switch (_bitMaskIdx)
        {
        case eSignUpInvalid::TEXTFILED_SIGNUP_PHONE_NUMBER:
            sWidgetId = ID_SIGNUP_TEXTFIELD_ENTER_PHONE_NUMBER;
            break;
        case eSignUpInvalid::TEXTFILED_SIGNUP_PASSWORD:
            sWidgetId = ID_SIGNUP_TEXTFIELD_ENTER_YOUR_PASSWORD;
            break;
        case eSignUpInvalid::TEXTFILED_SIGNUP_CONFIRM_PASSWORD:
            sWidgetId = ID_SIGNUP_TEXTFIELD_CONFIRM_YOUR_PASSWORD;
            break;
        case eSignUpInvalid::TEXTFILED_SIGNUP_FULL_NAME:
            sWidgetId = ID_SIGNUP_TEXTFIELD_ENTER_FULL_NAME;
            break;
        default:
            LOG_WARNING("-- SCPSScene::getChildIdByBitMaskIndex -- Invalid BitMask index!");
            break;
        }
        break;
    default:
        LOG_WARNING("-- SCPSScene::getChildIdByBitMaskIndex -- Invalid Scene Id!");
        break;
    }

    return sWidgetId;
}
