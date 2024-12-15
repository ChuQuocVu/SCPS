#include <Component/SCPSScene.h>
#include <Component/SCPSTextField.h>
#include <Component/SCPSLabel.h>
#include <ListView/View/SCPSListOTP.h>
#include <ListView/View/SCPSListCar.h>
#include <Event/SCPSEventHandler.h>
#include <Event/NotifyEvent.h>
#include <Common/SCPSShareData.h>
#include <Common/SCPSEnumDeclare.h>

SCPSScene::SCPSScene(QWidget *_parent, WidgetBase *_ref, const std::string &_id) : QWidget(_parent),
                                                                                   WidgetBase(_ref, _id),
                                                                                   SCPSEventReceiver(ecReceiverId::Scene)
{
    m_type = ecWidgetType::Scene;
}

bool SCPSScene::onInitialize(const std::string &_inputStr)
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

    // Get SceneId from m_id
    m_sceneId = SCPSEnumDeclare::getInstance()->convertToSceneId(m_id);

    return true;
}

void SCPSScene::onUpdate()
{
    switch (m_sceneId)
    {
    case ecSCPSScene::None:
        break;
    case ecSCPSScene::SCPSStartup:
        break;
    case ecSCPSScene::SCPSSignIn:
        break;
    case ecSCPSScene::SCPSSignUp:
        break;
    case ecSCPSScene::SCPSForgotPassWord:
        break;
    case ecSCPSScene::SCPSResetPassWord:
        break;
    case ecSCPSScene::SCPSHome:
        break;
    case ecSCPSScene::SCPSAddNewCar:
        break;
    case ecSCPSScene::SCPSMyCar:
    {
        SCPSListCar* pListCar = dynamic_cast<SCPSListCar*>(this->getChild(ID_MY_CAR_LIST_MY_CAR));
        pListCar->onUpdate();
        break;
    }
    case ecSCPSScene::SCPSBooking:
        break;
    case ecSCPSScene::SCPSProfile:
        break;
    case ecSCPSScene::SCPSAccountOptions:
        break;
    case ecSCPSScene::SCPSPersonalInformation:
        break;
    case ecSCPSScene::SCPSEditName:
        break;
    case ecSCPSScene::SCPSEditPhoneNumber:
        break;
    case ecSCPSScene::SCPSEditPassWord:
        break;
    case ecSCPSScene::SCPSSupportAndHelp:
        break;
    case ecSCPSScene::SCPSVerify:
        break;
    case ecSCPSScene::SCPSSceneVerifyFogotPassWord:
        break;
    case ecSCPSScene::SCPSSCeneNotifications:
        break;
    case ecSCPSScene::SCPSSCeneMyBooking:
        break;
    case ecSCPSScene::SCPSSCeneInvoices:
        break;
    case ecSCPSScene::MAX:
        break;
    default:
        break;
    }
}

void SCPSScene::onFinalize()
{
    for (auto child : m_childs)
    {
        child->onFinalize();
        SCPS_FREE_MEMORY(child)
    }
}

void SCPSScene::dispatchEvent(EventBase *_event)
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
        NotifyEvent *pEvent = dynamic_cast<NotifyEvent *>(_event);

        if (pEvent)
        {
            if (m_sceneId != pEvent->m_sceneId)
            {
                return;
            }
            this->processNotifyEvent(pEvent->m_notifyType, pEvent->m_sceneId, pEvent->m_arg1);
        }
        break;
    }
    default:
        break;
    }
}

bool SCPSScene::processNotifyEvent(const ecNotifyType &_notifyType, const ecSCPSScene &_sceneId, const int& _arg1)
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
        switch (_sceneId)
        {
        // Case Scene SignUp has invalid information
        case ecSCPSScene::SCPSSignUp:
        {
            int invalidBitMask = SharedData::getInstance()->getInvalidBitMask(_sceneId);
            if (invalidBitMask)
            {
                // Create WidgetBase pointer that handle all child widgets get from SignUp Scene
                WidgetBase *pWidget = nullptr;
                bool bWrongPass = false;
                bool bPhoneValid = false;
                for (int i = eSignUpInvalid::TEXTFILED_SIGNUP_PHONE_NUMBER; i < eSignUpInvalid::MAX; i++)
                {
                    if (invalidBitMask & BIT(i))
                    {
                        // Only set flag bWrongPass if TextField Confim Password is invalid
                        stSignUpInfo inforSignUp = SharedData::getInstance()->getSignUpInfomation();
                        /*stSignUpInfo* inforAcc = SharedData::getInstance()->GetInformationAccoutByPhone(inforSignUp.mPhoneNumber*/
                        stQueryAccountInfo inforAcc = SharedData::getInstance()->getQueryAccountInfo();
                        if (inforSignUp.mPhoneNumber.compare(inforAcc.mAccountId) == 0)
                        {
                            bPhoneValid = true;
                        }
                        else if(i == eSignUpInvalid::TEXTFILED_SIGNUP_CONFIRM_PASSWORD)
                        {
                            bWrongPass = true;
                        }

                        std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                        if (sWidgetId.compare("") != 0)
                        {
                            // Get Child by sWidgetId
                            pWidget = this->getChild(sWidgetId);
                            // If child widget is exist
                            if (pWidget)
                            {
                                SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(pWidget);
                                pTextField->setValid(false);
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
                // If Phone TextField is invalid -> Display label Password not match
                if (bPhoneValid)
                {
                    pWidget = getChild(ID_SIGNUP_LABEL_REGISTERED_PHONE_NUMBER);
                    pWidget->toWidgetInterface()->setVisible(true);
                    pWidget = getChild(ID_SIGNUP_LABEL_PASSWORD_NOT_MATCH);
                    pWidget->toWidgetInterface()->setVisible(false);
                    pWidget = getChild(ID_SIGNUP_LABEL_MISSING_INFORMATION);
                    pWidget->toWidgetInterface()->setVisible(false);
                }
                else if (bWrongPass)
                {
                    pWidget = getChild(ID_SIGNUP_LABEL_PASSWORD_NOT_MATCH);
                    pWidget->toWidgetInterface()->setVisible(true);
                    pWidget = getChild(ID_SIGNUP_LABEL_MISSING_INFORMATION);
                    pWidget->toWidgetInterface()->setVisible(false);
                }
                // If Confirm Password TextField is valid and another TextField is invalid -> Display label missing information
                else
                {
                    pWidget = getChild(ID_SIGNUP_LABEL_PASSWORD_NOT_MATCH);
                    pWidget->toWidgetInterface()->setVisible(false);
                    pWidget = getChild(ID_SIGNUP_LABEL_MISSING_INFORMATION);
                    pWidget->toWidgetInterface()->setVisible(true);
                }
            }
            else
            {
                LOG_WARNING("Invalid BitMask is not set!");
                bRtn = false;
            }
            break;
        }
        case ecSCPSScene::SCPSSignIn:
        {
            WidgetBase* pWidget = nullptr;
            bool bWrongPhone = false;
            bool bWrongPass = false;
            int invalidBitMask = SharedData::getInstance()->getInvalidBitMask(_sceneId);

            if (invalidBitMask)
            {
                for (int i = eSignInInvalid::TEXTFILED_SIGNIN_PHONE_NUMBER; i < eSignInInvalid::MAX_SIGNIN; i++)
                {
                    if (i == eSignInInvalid::TEXTFILED_SIGNIN_PHONE_NUMBER || i == eSignInInvalid::TEXTFILED_SIGNIN_PASSWORD)
                    {
                        bWrongPhone = true;
                        bWrongPass = true;
                    }

                    if (invalidBitMask & BIT(i))
                    {
                        std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                        if (sWidgetId.compare("") != 0)
                        {
                            // Get Child by sWidgetId
                            pWidget = this->getChild(sWidgetId);
                            // If child widget is exist
                            if (pWidget)
                            {
                                SCPSTextField* pTextField = dynamic_cast<SCPSTextField*>(pWidget);
                                pTextField->setValid(false);
                            }
                            else
                            {
                                LOG_ERROR("Pointer handle SignIn PhoneNumber TextField is NULL or Invalid!");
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
            }
            else
            {
                LOG_WARNING("Invalid BitMask is not set!");
                bRtn = false;
            }

            

            pWidget = nullptr;
            // If Confirm Password TextField is invalid -> Display label invalid information
            if (bWrongPhone || bWrongPass)
            {
                pWidget = getChild(ID_SIGNIN_LABEL_INVALID_INFORMATION);
                pWidget->toWidgetInterface()->setVisible(true);
                pWidget = getChild(ID_SIGNIN_LABEL_FORGOT_PASSWORD);
                pWidget->toWidgetInterface()->setVisible(false);
                pWidget = getChild(ID_SIGNIN_LABEL_FORGOT_PASSWORD_MOVE);
                pWidget->toWidgetInterface()->setVisible(true);
            }
            break;
        }
        case ecSCPSScene::SCPSForgotPassWord:
        {
            WidgetBase *pWidget = nullptr;
            bool bWrongPhone = true;
            int invalidBitMask = SharedData::getInstance()->getInvalidBitMask(_sceneId);
            for (int i = eForgotPassWordNumber::TEXFIELD_PHONE_NUMBER_FORGOTPW; i < eForgotPassWordNumber::FORGOTPW_MAX; i++)
            {
                if (invalidBitMask & BIT(i))
                {
                    // Only set flag phone if TextField phone nummber is invalid
                    stPhoneForgotInfor phoneNumber = SharedData::getInstance()->getPhoneNumberForgot();

                    if (phoneNumber.mPhoneNumber.compare("") == 0)
                    {
                        bWrongPhone = false;
                    }

                    std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                    if (sWidgetId.compare("") != 0)
                    {
                        // Get Child by sWidgetId
                        pWidget = this->getChild(sWidgetId);
                        // If child widget is exist
                        if (pWidget)
                        {
                            SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(pWidget);
                            pTextField->setValid(false);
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
            // If Confirm Password TextField is invalid -> Display label Password not match
            if (bWrongPhone)
            {
                pWidget = getChild(ID_FORGOT_PASSWORD_LABEL_PHONE_NOT_MATCH);
                pWidget->toWidgetInterface()->setVisible(true);
                pWidget = getChild(ID_FORGOT_PASSWORD_LABEL_MISSING_INFORMATION);
                pWidget->toWidgetInterface()->setVisible(false);
            }
            // If Confirm Password TextField is valid and another TextField is invalid -> Display label missing information
            else
            {
                pWidget = getChild(ID_FORGOT_PASSWORD_LABEL_PHONE_NOT_MATCH);
                pWidget->toWidgetInterface()->setVisible(false);
                pWidget = getChild(ID_FORGOT_PASSWORD_LABEL_MISSING_INFORMATION);
                pWidget->toWidgetInterface()->setVisible(true);
            }
            break;
        }
        case ecSCPSScene::SCPSResetPassWord:
        {
            WidgetBase *pWidget = nullptr;
            bool bWrongPass = false;
            int invalidBitMask = SharedData::getInstance()->getInvalidBitMask(_sceneId);
            for (int i = eResetPassWord::TEXTFIELD_ENTER_NEW_PASSWORD; i < eResetPassWord::RESETPW_MAX; i++)
            {
                if (invalidBitMask & BIT(i))
                {
                    // Only set flag bWrongPass if TextField Confim Password is invalid
                    if (i == eResetPassWord::TEXTFIELD_CONFIRM_PASSWORD)
                    {
                        bWrongPass = true;
                    }

                    std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                    if (sWidgetId.compare("") != 0)
                    {
                        // Get Child by sWidgetId
                        pWidget = this->getChild(sWidgetId);
                        // If child widget is exist
                        if (pWidget)
                        {
                            SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(pWidget);
                            pTextField->setValid(false);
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
            if (bWrongPass)
            {
                pWidget = getChild(ID_RESET_PASSWORD_LABEL_NEW_PASSWORD_NOT_MATCH);
                pWidget->toWidgetInterface()->setVisible(true);
            }
            break;
        }
        case ecSCPSScene::SCPSVerify:
        {
            this->changeToState(ecSceneState::VERIFY_INVALID_OTP);
            break;
        }
        case ecSCPSScene::SCPSSceneVerifyFogotPassWord:
        {
            if (m_sceneId != ecSCPSScene::SCPSSceneVerifyFogotPassWord)
                break;
            WidgetBase* pWidget = nullptr;
            pWidget = getChild(ID_VERIFY_LIST_OTP);
            dynamic_cast<SCPSListOTP*>(pWidget)->clearOTP();
            pWidget = getChild(ID_VERIFY_FORGOT_PASS_LABEL_OTP_INVALID);
            pWidget->toWidgetInterface()->setVisible(true);
            
            break;
        }
        case ecSCPSScene::SCPSEditPhoneNumber:
        {
            WidgetBase* pWidget = nullptr;
            pWidget = getChild(ID_EDIT_PHONE_TEXTFIELD_EDIT_PHONE);
            if (pWidget)
            {
                SCPSTextField* pTextField = dynamic_cast<SCPSTextField*>(pWidget);
                pTextField->setValid(false);
            }
            else
            {
                LOG_ERROR("Get text field edit phone failded");
            }

            pWidget = nullptr;
            pWidget = getChild(ID_EDIT_PHONE_LABEL_EDIT_PHONE_SUCCESS);
            pWidget->toWidgetInterface()->setVisible(false);
            pWidget = getChild(ID_EDIT_PHONE_LABEL_EDIT_PHONE_VALIDED);
            pWidget->toWidgetInterface()->setVisible(true);

            break;
        }
        case ecSCPSScene::SCPSEditPassWord:
        {
            int invalidBitMask = SharedData::getInstance()->getInvalidBitMask(_sceneId);
            if (invalidBitMask)
            {
                // Create WidgetBase pointer that handle all child widgets get from SignUp Scene
                WidgetBase* pWidget = nullptr;
                bool bWrongPassOld = false;
                for (int i = eChangedPassWord::TEXTFIELD_ENTER_OLD_PASSWORD_EDIT; i < eChangedPassWord::CHANGEDPW_MAX; i++)
                {
                    if (invalidBitMask & BIT(i))
                    {
                        // Only set flag bWrongPass if TextField Confim Password is invalid
                        stSignUpInfo inforSignUp = SharedData::getInstance()->getSignUpInfomation();
                        stSignUpInfo* inforAcc = SharedData::getInstance()->GetInformationAccoutByPhone(inforSignUp.mPhoneNumber);
                        if (i == eChangedPassWord::TEXTFIELD_ENTER_OLD_PASSWORD_EDIT)
                        {
                            bWrongPassOld = true;
                        }

                        std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                        if (sWidgetId.compare("") != 0)
                        {
                            // Get Child by sWidgetId
                            pWidget = this->getChild(sWidgetId);
                            // If child widget is exist
                            if (pWidget)
                            {
                                SCPSTextField* pTextField = dynamic_cast<SCPSTextField*>(pWidget);
                                pTextField->setValid(false);
                            }
                            else
                            {
                                LOG_ERROR("Pointer handle EDIT PASS TextField is NULL or Invalid!");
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
                if (bWrongPassOld)
                {
                    pWidget = getChild(ID_EDIT_PASS_LABEL_PASSWORD_OLD_WRONG);
                    pWidget->toWidgetInterface()->setVisible(true);
                    pWidget = getChild(ID_EDIT_PASS_LABEL_CHANGE_SUCCESS);
                    pWidget->toWidgetInterface()->setVisible(false);
                    pWidget = getChild(ID_EDIT_PASS_LABEL_PASSWORD_NOT_MATCH);
                    pWidget->toWidgetInterface()->setVisible(false);
                }
                else
                {
                    pWidget = getChild(ID_EDIT_PASS_LABEL_PASSWORD_OLD_WRONG);
                    pWidget->toWidgetInterface()->setVisible(false);
                    pWidget = getChild(ID_EDIT_PASS_LABEL_CHANGE_SUCCESS);
                    pWidget->toWidgetInterface()->setVisible(false);
                    pWidget = getChild(ID_EDIT_PASS_LABEL_PASSWORD_NOT_MATCH);
                    pWidget->toWidgetInterface()->setVisible(true);
                }
            }
            else
            {
                LOG_WARNING("Invalid BitMask is not set!");
                bRtn = false;
            }
            break;
        }
        case ecSCPSScene::SCPSAddNewCar:
        {
            // Set 2 textfiled is in valid
            SCPSTextField* pTextField = nullptr;
            pTextField = dynamic_cast<SCPSTextField*>(this->getChild(ID_ADD_NEW_CAR_TEXTFIELD_LICENSE_PLATE));
            pTextField->setValid(false);
            pTextField = dynamic_cast<SCPSTextField*>(this->getChild(ID_ADD_NEW_CAR_TEXTFIELD_BRAND));
            pTextField->setText("");
            pTextField->setValid(false);

            // Show warning
            SCPSLabel* pWarningLabel = dynamic_cast<SCPSLabel*>(this->getChild(ID_ADD_NEW_CAR_LABEL_LICENSE_ALREADY_REGISTERED));
            pWarningLabel->setVisible(true);
            break;
        }
        default:
            break;
        }

        break;
    }
    case ecNotifyType::Notify_All_Valid_Information:
    {
        switch (_sceneId)
        {
        case ecSCPSScene::SCPSSignUp:
        {
            WidgetBase *pWidget = nullptr;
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
                        SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(pWidget);
                        pTextField->setValid(true);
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
                pWidget->toWidgetInterface()->setVisible(true);
                pWidget = getChild(ID_SIGNUP_LABEL_PASSWORD_NOT_MATCH);
                pWidget->toWidgetInterface()->setVisible(true);
            }
            break;
        }
        case ecSCPSScene::SCPSSignIn:
        {
            WidgetBase* pWidget = nullptr;
            // Set all textfield border to normal if all information is valid
            for (int i = eSignInInvalid::TEXTFILED_SIGNIN_PHONE_NUMBER; i < eSignInInvalid::MAX_SIGNIN; i++)
            {
                std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                if (sWidgetId.compare("") != 0)
                {
                    // Get Child by sWidgetId
                    pWidget = this->getChild(sWidgetId);
                    // If child widget is exist
                    if (pWidget)
                    {
                        SCPSTextField* pTextField = dynamic_cast<SCPSTextField*>(pWidget);
                        pTextField->setValid(true);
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
                pWidget = getChild(ID_SIGNIN_LABEL_INVALID_INFORMATION);
                pWidget->toWidgetInterface()->setVisible(true);
                pWidget = getChild(ID_SIGNIN_LABEL_FORGOT_PASSWORD);
                pWidget->toWidgetInterface()->setVisible(false);
                pWidget = getChild(ID_SIGNIN_LABEL_FORGOT_PASSWORD_MOVE);
                pWidget->toWidgetInterface()->setVisible(true);
            }
            break;
        }
        case ecSCPSScene::SCPSResetPassWord:
        {
            WidgetBase *pWidget = nullptr;
            // Set all textfield border to normal if all information is valid
            for (int i = eResetPassWord::TEXTFIELD_ENTER_NEW_PASSWORD; i < eResetPassWord::RESETPW_MAX; i++)
            {
                std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                if (sWidgetId.compare("") != 0)
                {
                    // Get Child by sWidgetId
                    pWidget = this->getChild(sWidgetId);
                    // If child widget is exist
                    if (pWidget)
                    {
                        SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(pWidget);
                        pTextField->setValid(true);
                    }
                    else
                    {
                        LOG_ERROR("Pointer handle Reset password TextField is NULL or Invalid!");
                        bRtn = false;
                    }
                }
                else
                {
                    LOG_ERROR("WidgetId is Empty or Invalid!");
                    bRtn = false;
                }

                // Hide all warning lable if all textfield is valid
                pWidget = getChild(ID_RESET_PASSWORD_LABEL_NEW_PASSWORD_NOT_MATCH);
                pWidget->toWidgetInterface()->setVisible(false);

                pWidget = getChild(ID_RESET_PASSWORD_LABEL_PASSWORD_CHANGED_SUCCESSFULLY);
                pWidget->toWidgetInterface()->setVisible(true);

                pWidget = getChild(ID_RESET_PASSWORD_BUTTON_BACK_TO_LOGIN);
                pWidget->toWidgetInterface()->setVisible(true);

                pWidget = getChild(ID_RESET_PASSWORD_BUTTON_SAVE);
                pWidget->toWidgetInterface()->setVisible(false);

                pWidget = getChild(ID_RESET_PASSWORD_TEXTFIELD_ENTER_NEWPASSWORD);
                SCPSTextField *pEnterNewpass = dynamic_cast<SCPSTextField *>(pWidget);
                pEnterNewpass->setText("");

                pWidget = getChild(ID_RESET_PASSWORD_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD);
                SCPSTextField *pConFirmPasss = dynamic_cast<SCPSTextField *>(pWidget);
                pConFirmPasss->setText("");
            }
            break;
        }
        case ecSCPSScene::SCPSEditName:
        {
            WidgetBase* pWidget = nullptr;
            pWidget = getChild(ID_EDIT_NAME_LABEL_EDIT_NAME_SUCCESS);
            pWidget->toWidgetInterface()->setVisible(true);
            break;
        }
        case ecSCPSScene::SCPSEditPhoneNumber:
        {
            WidgetBase* pWidget = nullptr;
            pWidget = getChild(ID_EDIT_PHONE_LABEL_EDIT_PHONE_VALIDED);
            pWidget->toWidgetInterface()->setVisible(false);
            pWidget = getChild(ID_EDIT_PHONE_LABEL_EDIT_PHONE_SUCCESS);
            pWidget->toWidgetInterface()->setVisible(true);
            break;
        }
        case ecSCPSScene::SCPSEditPassWord:
        {
            WidgetBase* pWidget = nullptr;
            for (int i = eChangedPassWord::TEXTFIELD_ENTER_OLD_PASSWORD_EDIT; i < eChangedPassWord::CHANGEDPW_MAX; i++)
            {
                std::string sWidgetId = getChildIdByBitMaskIndex(_sceneId, i);
                if (sWidgetId.compare("") != 0)
                {
                    // Get Child by sWidgetId
                    pWidget = this->getChild(sWidgetId);
                    // If child widget is exist
                    if (pWidget)
                    {
                        SCPSTextField* pTextField = dynamic_cast<SCPSTextField*>(pWidget);
                        pTextField->setValid(true);
                        pTextField->setText("");
                    }
                    else
                    {
                        LOG_ERROR("Pointer handle change password TextField is NULL or Invalid!");
                        bRtn = false;
                    }
                }
                else
                {
                    LOG_ERROR("WidgetId is Empty or Invalid!");
                    bRtn = false;
                }
            }
            pWidget = getChild(ID_EDIT_PASS_LABEL_PASSWORD_OLD_WRONG);
            pWidget->toWidgetInterface()->setVisible(false);
            pWidget = getChild(ID_EDIT_PASS_LABEL_CHANGE_SUCCESS);
            pWidget->toWidgetInterface()->setVisible(true);
            pWidget = getChild(ID_EDIT_PASS_LABEL_PASSWORD_NOT_MATCH);
            pWidget->toWidgetInterface()->setVisible(false);
            break;
        }
        default:
            break;
        }
        break;
        }
    case ecNotifyType::Notify_Time_Expired:
    {
        ecSCPSScene curSceneId = SharedData::getInstance()->getCurrentScene();
        if (curSceneId == ecSCPSScene::None || curSceneId == ecSCPSScene::MAX)
        {
            LOG_ERROR("Current Scene is Invalid!");
            break;
        }

        switch (curSceneId)
        {
        case ecSCPSScene::SCPSVerify:
        {
            this->changeToState(ecSceneState::VERIFY_TIME_EXPIRED);
            break;
        }
        default:
            break;
        }
        break;
    }
    case ecNotifyType::Notify_Update_List:
    {
        switch (_sceneId)
        {
        case ecSCPSScene::SCPSMyCar:
        {
            SCPSListCar* pListCar = dynamic_cast<SCPSListCar*>(this->getChild(ID_MY_CAR_LIST_MY_CAR));
            if (pListCar)
            {
                if (_arg1 == eNotifySubType::NotifySubType_List_Add_New)
                {
                    stCarInfo carInfo = SharedData::getInstance()->getCarInformation();
                    pListCar->addNewCar(carInfo.mLicensePlate, carInfo.mBrand, true);
                    pListCar->onUpdate();
                }
                else if (_arg1 == eNotifySubType::NotifySubType_List_Remove)
                {
                    stCarRemoveInfo removeInfo = SharedData::getInstance()->getVehicleRemoveInfo();
                    pListCar->removeCarAt(removeInfo.m_removeIndex);
                }
                else if (_arg1 == eNotifySubType::NotifySubType_List_Clear)
                {
                    // Clear all list
                    pListCar->reset();
                }
                else
                {
                    // No action
                }
            }
            else
            {
                LOG_ERROR("Cannot get List Car!");
                bRtn = false;
            }
            break;
        }
        case ecSCPSScene::SCPSSCeneMyBooking:
        {
            SCPSListCar* pListBooking = dynamic_cast<SCPSListCar*>(this->getChild(ID_MY_CAR_LIST_MY_CAR));
            if (pListBooking)
            {
                if (_arg1 == eNotifySubType::NotifySubType_List_Add_New)
                {
                    // Create new Booking Record of list
                    stBookingRecord record = SharedData::getInstance()->getBookingRecordInfomation();
                    pListBooking->addNewCar(record);
                    pListBooking->onUpdate();
                }
                else if (_arg1 == eNotifySubType::NotifySubType_List_Refresh)
                {
                    QList<stBookingRecord> bookingRecordList = SharedData::getInstance()->getBookingRecordInfoList();
                    pListBooking->refreshList(bookingRecordList);
                }
                //else if (_arg1 == eNotifySubType::NotifySubType_List_Remove)
                //{
                //    stCarRemoveInfo removeInfo = SharedData::getInstance()->getVehicleRemoveInfo();
                //    pListBooking->removeCarAt(removeInfo.m_removeIndex);
                //}
                else if (_arg1 == eNotifySubType::NotifySubType_List_Clear)
                {
                    // Clear all list
                    pListBooking->reset();
                }
                else
                {
                    // No action
                }
            }
            else
            {
                LOG_ERROR("Cannot get List My Booking!");
                bRtn = false;
            }
            break;
        }
        case ecSCPSScene::SCPSSCeneInvoices:
        {
            SCPSListCar* pListInvoce = dynamic_cast<SCPSListCar*>(this->getChild(ID_MY_CAR_LIST_MY_CAR));
            if (pListInvoce)
            {
                if (_arg1 == eNotifySubType::NotifySubType_List_Add_New)
                {
                    // Create new Booking Record of list
                    stInvoice invoice = SharedData::getInstance()->getInvoiceInformation();
                    pListInvoce->addNewCar(invoice);
                    pListInvoce->onUpdate();
                }
                else if (_arg1 == eNotifySubType::NotifySubType_List_Refresh)
                {
                    QList<stInvoice> invoiceList = SharedData::getInstance()->getInvoiceInfoList();
                    pListInvoce->refreshList(invoiceList);
                }
                //else if (_arg1 == eNotifySubType::NotifySubType_List_Remove)
                //{
                //    stCarRemoveInfo removeInfo = SharedData::getInstance()->getVehicleRemoveInfo();
                //    pListInvoce->removeCarAt(removeInfo.m_removeIndex);
                //}
                else if (_arg1 == eNotifySubType::NotifySubType_List_Clear)
                {
                    // Clear all list
                    pListInvoce->reset();
                }
                else
                {
                    // No action
                }
            }
            else
            {
                LOG_ERROR("Cannot get List Invoice!");
                bRtn = false;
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

std::string SCPSScene::getChildIdByBitMaskIndex(const ecSCPSScene &_sceneId, const int &_bitMaskIdx)
{
    std::string sWidgetId = "";
    switch (_sceneId)
    {
    case ecSCPSScene::SCPSSignUp:
    {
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
    }
    case ecSCPSScene::SCPSForgotPassWord:
    {
        switch (_bitMaskIdx)
        {
        case eForgotPassWordNumber::TEXFIELD_PHONE_NUMBER_FORGOTPW:
            sWidgetId = ID_FORGOT_PASSWORD_TEXTFIELD_ENTER_PHONE_NUMBER;
            break;
        default:
            LOG_WARNING("-- SCPSScene::getChildIdByBitMaskIndex -- Invalid BitMask index!");
            break;
        }
        break;
    }
    case ecSCPSScene::SCPSSignIn:
    {
        switch (_bitMaskIdx)
        {
        case eSignInInvalid::TEXTFILED_SIGNIN_PHONE_NUMBER:
            sWidgetId = ID_SIGNIN_TEXTFIELD_ENTER_PHONE_NUMBER;
            break;
        case eSignInInvalid::TEXTFILED_SIGNIN_PASSWORD:
            sWidgetId = ID_SIGNIN_TEXTFIELD_ENTER_YOUR_PASSWORD;
            break;
        default:
            break;
        }
        break;
    }
    case ecSCPSScene::SCPSResetPassWord:
    {
        switch (_bitMaskIdx)
        {
        case eResetPassWord::TEXTFIELD_ENTER_NEW_PASSWORD:
            sWidgetId = ID_RESET_PASSWORD_TEXTFIELD_ENTER_NEWPASSWORD;
            break;
        case eResetPassWord::TEXTFIELD_CONFIRM_PASSWORD:
            sWidgetId = ID_RESET_PASSWORD_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD;
            break;
        default:
            break;
        }
        break;
    }
    case ecSCPSScene::SCPSEditPassWord:
    {
        switch (_bitMaskIdx)
        {
        case eChangedPassWord::TEXTFIELD_ENTER_OLD_PASSWORD_EDIT:
            sWidgetId = ID_EDIT_PASS_TEXTFIELD_ENTER_OLD_PASS;
            break;
        case eChangedPassWord::TEXTFIELD_ENTER_NEW_PASSWORD_EDIT:
            sWidgetId = ID_EDIT_PASS_TEXTFIELD_ENTER_YOUR_NEW_PASSWORD;
            break;
        case eChangedPassWord::TEXTFIELD_CONFIRM_PASSWORD_EDIT:
            sWidgetId = ID_EDIT_PASS_TEXTFIELD_CONFIRM_YOUR_NEW_PASSWORD;
            break;
        default:
            break;
        }
    }
    default:
        LOG_WARNING("-- SCPSScene::getChildIdByBitMaskIndex -- Invalid Scene Id!");
        break;
    }
    
    return sWidgetId;
}

ecSCPSScene SCPSScene::getSceneId()
{
    return m_sceneId;
}

void SCPSScene::changeToState(const ecSceneState &_state)
{
    if (_state == ecSceneState::None || _state == ecSceneState::MAX)
    {
        LOG_ERROR("SCPSScene::changeToState -- Invalid new state!");
        return;
    }

    m_state = _state;

    switch (_state)
    {
    case ecSceneState::VERIFY_DEFAULT:
    {
        if (m_sceneId != ecSCPSScene::SCPSVerify)
            break;

        WidgetBase *pWidget = nullptr;

        // Move all OTP Fields to origin position
        pWidget = this->getChild(ID_VERIFY_LIST_OTP);
        pWidget->toWidgetInterface()->move(pWidget->getMainFormat().mLeftPadding, pWidget->getMainFormat().mTopPadding);

        // Set all widgets visibility to default
        for (auto child : m_childs)
        {
            child->toWidgetInterface()->setVisible(child->getMainFormat().mVisible);
        }

        // Reset OTP val
        dynamic_cast<SCPSListOTP *>(pWidget)->clearOTP();
        SharedData::getInstance()->setResetOTPFlag(true);

        break;
    }
    case ecSceneState::VERIFY_INVALID_OTP:
    {
        if (m_sceneId != ecSCPSScene::SCPSVerify)
            break;

        WidgetBase *pWidget = nullptr;

        // Move all OTP Fields down by verical for 38 distance
        pWidget = this->getChild(ID_VERIFY_LIST_OTP);
        double moveYFactor = (this->height() * 38) / (double)m_mainFormat.mFigmaHeigh;
        pWidget->toWidgetInterface()->move(pWidget->getMainFormat().mLeftPadding, pWidget->getMainFormat().mTopPadding + moveYFactor);

        // Clear OTP
        dynamic_cast<SCPSListOTP *>(pWidget)->clearOTP();

        // Show label OTP invalid
        pWidget = this->getChild(ID_VERIFY_LABEL_OTP_INVALID);
        pWidget->toWidgetInterface()->setVisible(true);

        // Hide label notice resend code
        pWidget = this->getChild(ID_VERIFY_LABEL_NOTICE_RESEND_CODE);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(false);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Label notice enter code from Verify Scene");
            break;
        }

        // Hide label timer countDown
        pWidget = this->getChild(ID_VERIFY_LABEL_COUNT_DOWN);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(false);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Label count down from Verify Scene");
            break;
        }

        // Hide label resend
        pWidget = this->getChild(ID_VERIFY_LABEL_RESEND);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(false);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Label count down from Verify Scene");
            break;
        }

        break;
    }
    case ecSceneState::VERIFY_TIME_EXPIRED:
    {
        if (m_sceneId != ecSCPSScene::SCPSVerify)
            break;

        WidgetBase *pWidget = nullptr;

        // Move all OTP Fields down by verical for 38 distance
        pWidget = this->getChild(ID_VERIFY_LIST_OTP);
        double moveYFactor = (this->height() * 38) / (double)m_mainFormat.mFigmaHeigh;
        pWidget->toWidgetInterface()->move(pWidget->getMainFormat().mLeftPadding, pWidget->getMainFormat().mTopPadding + moveYFactor);

        // Clear OTP
        dynamic_cast<SCPSListOTP *>(pWidget)->clearOTP();

        // Hide Button Submit
        pWidget = this->getChild(ID_VERIFY_BUTTON_SUBMIT);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(false);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Button Submit from Verify Scene");
            break;
        }

        // Hide label notice resend code
        pWidget = this->getChild(ID_VERIFY_LABEL_NOTICE_RESEND_CODE);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(false);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Label notice enter code from Verify Scene");
            break;
        }

        // Hide label resend
        pWidget = this->getChild(ID_VERIFY_LABEL_RESEND);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(false);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Label count down from Verify Scene");
            break;
        }

        // Hide label timer countDown
        pWidget = this->getChild(ID_VERIFY_LABEL_COUNT_DOWN);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(false);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Label count down from Verify Scene");
            break;
        }

        // Show Button Exit
        pWidget = this->getChild(ID_VERIFY_BUTTON_EXIT);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(true);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Button Exit from Verify Scene");
            break;
        }

        // Show Button Resend
        pWidget = this->getChild(ID_VERIFY_BUTTON_RESEND);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(true);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Button Resend from Verify Scene");
            break;
        }

        // Show Label OTP Expired
        pWidget = this->getChild(ID_VERIFY_LABEL_OTP_EXPIRED);
        if (pWidget)
        {
            pWidget->toWidgetInterface()->setVisible(true);
        }
        else
        {
            LOG_ERROR("SCPSScene::processNotifyEvent -- Cannot get Verify Expired from Verify Scene");
            break;
        }

        break;
    }
    case ecSceneState::SignUp_DEFAULT:
    {
        if (m_sceneId != ecSCPSScene::SCPSSignUp)
            break;

        WidgetBase *pWidget = nullptr;
        // Set all textfield border to normal if all information is valid
        for (int i = eSignUpInvalid::TEXTFILED_SIGNUP_PHONE_NUMBER; i < eSignUpInvalid::MAX; i++)
        {
            std::string sWidgetId = getChildIdByBitMaskIndex(m_sceneId, i);
            if (sWidgetId.compare("") != 0)
            {
                // Get Child by sWidgetId
                pWidget = this->getChild(sWidgetId);
                // If child widget is exist
                if (pWidget)
                {
                    SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(pWidget);
                    pTextField->setValid(true);
                    // Clear text
                    pTextField->setText("");
                }
                else
                {
                    LOG_ERROR("Pointer handle SignUp PhoneNumber TextField is NULL or Invalid!");
                }
            }
            else
            {
                LOG_ERROR("WidgetId is Empty or Invalid!");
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
        LOG_WARNING("SCPSScene::changeToState -- State is not supported yet!");
        break;
    }
}

ecSceneState SCPSScene::getState()
{
    return m_state;
}
