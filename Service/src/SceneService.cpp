#include <SceneService.h>
#include <Event/SCPSEventHandler.h>
#include <Event/MethodEvent.h>
#include <Event/NotifyEvent.h>
#include <Event/TransitionEvent.h>
#include <Factory/Creator.h>
#include <Controller/SCPSMethod.h>
#include <SCPSSceneType.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSShareData.h>
#include <SCPSControl/SceneControl.h>

SceneService::SceneService() : ServiceBase()
{
    m_pSceneControl = nullptr;
    m_serviceId = ecServiceId::Scene;
}

bool SceneService::onInitialize()
{
    // Init Control
    if (!m_pSceneControl)
    {
        m_pSceneControl = new SceneControl();
        if (!m_pSceneControl)
        {
            LOG_INFO("Failed to create SceneControl!");
            return false;
        }
    }

    if (!m_pSceneControl->onInitialize())
    {
        LOG_INFO("Failed to init SceneControl!");
        return false;
    }

    return true;
}

void SceneService::onFinalize()
{
    if (!SCPSEventHandler::getInstance()->removeReceiver(this))
    {
        LOG_ERROR("Failed to unregister Screen from receiver list!");
    }

    if (m_pSceneControl)
    {
        SCPS_FREE_MEMORY(m_pSceneControl);
    }
}

void SceneService::onUpdate()
{
    // Nothing to do at this moment
}

bool SceneService::action(const int &_actionID, const int &_arg1)
{
    bool bRtn = true;
    ecSceneActionID actionID = static_cast<ecSceneActionID>(_actionID);
    switch (actionID)
    {
    case ecSceneActionID::Scene_SignIn_Button_Pressed:
    {
        // Call to SceneControl
        m_pSceneControl->signIn();
        break;
    }
    case ecSceneActionID::Scene_SignUp_Button_Pressed:
    {
        m_pSceneControl->signUp();
        break;
    }
    case ecSceneActionID::Scene_Button_Next_Forgot_PassWord:
    {
        m_pSceneControl->NextButtonPressed();
        break;
    }
    case ecSceneActionID::Scene_Button_Save_Reset_PassWord:
    {
        m_pSceneControl->SaveButtonPressed();
        break;
    }
    case ecSceneActionID::Scene_Verify_Label_Resend_Pressed:
    {
        m_pSceneControl->resendOTP(_arg1);
        break;
    }
    case ecSceneActionID::Scene_Verify_Forgot_Pass_Label_Resend_Pressed:
    {
        m_pSceneControl->resendOTP(_arg1);
        break;
    }
    case ecSceneActionID::Scene_Verify_Button_Submit_Pressed:
    {
        m_pSceneControl->submitOTP();
        break;
    }
    case ecSceneActionID::Scene_Verify_Forgot_Pass_Button_Submit_Pressed:
    {
        m_pSceneControl->submitOTPForgotPass();
        break;
    }
    case ecSceneActionID::Scene_Verify_Button_Resend_Pressed:
    {
        m_pSceneControl->resendOTP(_arg1);
        break;
    }
    case ecSceneActionID::Scene_Verify_Button_Exit_Pressed:
    {
        m_pSceneControl->exitOTP();
        break;
    }
    case ecSceneActionID::Scene_Button_Navigation_Home:
    {   
        m_pSceneControl->PressedHomeNavigation();
        break;
    }
    case ecSceneActionID::Scene_Button_Navigation_Notifications:
    {
        m_pSceneControl->PressedNotificationsNavigation();
        break;
    }
    case ecSceneActionID::Scene_Button_Navigation_Profile:
    {
        m_pSceneControl->PressedProfileNavigation();
        break;
    }
    case ecSceneActionID::Scene_Button_Personal_Information:
    {
        m_pSceneControl->EditPersonalInformation();
        break;
    }
    case ecSceneActionID::Scene_Button_Save_EditName:
    {
        m_pSceneControl->SaveEditNewName();
        break;
    }
    case ecSceneActionID::Scene_Button_Save_EditPhone:
    {
        m_pSceneControl->SaveEditNewPhone();
        break;
    }
    case ecSceneActionID::Scene_EditPass_Button_ChangePass:
    {
        m_pSceneControl->ChangedPassWordPress();
        break;
    }
    case ecSceneActionID::Scene_New_Booking_Button_Button_Pressed:
    {
        m_pSceneControl->requestNewBooking();
        break;
    }
    default:
        break;
    }

    return bRtn;
}

void SceneService::dispatchEvent(EventBase *_event)
{
    if (!_event || ecEventType::None == _event->getType())
    {
        LOG_ERROR("Event is invalid");
        return;
    }
}
