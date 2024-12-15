#include <Controller/SCPSMethod.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>
#include <SCPS.h>
#include <SCPSCommonType.h>
#include <SCPSSceneType.h>
#include <Component/SCPSTextField.h>
#include <Controller/SCPSSceneManager.h>
#include <Event/SCPSEventHandler.h>
#include <Event/TransitionEvent.h>
#include<Event/MethodEvent.h>

bool SCPSMethod::common_method(const ecMethodId &_methodId, WidgetBase *_object, const std::string &_objectName, const std::string &_keyword, const int &_arg1, const int &_arg2)
{
    // All methodIds related to Scene will be implemented here!
    std::string methodMsg = "-- common_method -- Trigger MethodId: " + SCPSEnumDeclare::getInstance()->convertToMethodString(_methodId);

    bool bRtn = true;
    switch (_methodId)
    {
    case ecMethodId::Scene_Global_Next_Button_Pressed:
    {
        // Implement logic here...

        break;
    }
    case ecMethodId::Scene_Show_PassWord:
    {
        SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(_object->getParent());
        if (pTextField)
        {
            // Set display mode to Normal Mode
            pTextField->setEchoMode(QLineEdit::Normal);
            // Hide "Show password" button
            _object->toWidgetInterface()->setVisible(false);

            // Show "Hide password" button
            WidgetBase *pHidePasswordButton = pTextField->getChild(ID_ICON_HIDE_PASSWORD);
            if (pHidePasswordButton)
            {
                pHidePasswordButton->toWidgetInterface()->setVisible(true);
            }
            else
            {
                LOG_ERROR("Pointer point to Hide Password button is NULL or Invalid!");
                bRtn = false;
            }
        }
        else
        {
            LOG_ERROR("Pointer point to parent TextField is NULL or Invalid!");
            bRtn = false;
        }
        break;
    }
    case ecMethodId::Scene_Hide_PassWord:
    {
        SCPSTextField *pTextField = dynamic_cast<SCPSTextField *>(_object->getParent());
        if (pTextField)
        {
            // Set display mode to Password Mode
            pTextField->setEchoMode(QLineEdit::Password);
            // Hide "Hide password" button
            _object->toWidgetInterface()->setVisible(false);

            // Show "Show password" button
            WidgetBase *pHidePasswordButton = pTextField->getChild(ID_ICON_SHOW_PASSWORD);
            if (pHidePasswordButton)
            {
                pHidePasswordButton->toWidgetInterface()->setVisible(true);
            }
            else
            {
                LOG_ERROR("Pointer point to Hide Password button is NULL or Invalid!");
                bRtn = false;
            }
        }
        else
        {
            LOG_ERROR("Pointer point to parent TextField is NULL or Invalid!");
            bRtn = false;
        }
        break;
    }
    case ecMethodId::Scene_Global_Back_Button_Pressed:
    {
        ecSCPSScene preScene = SCPSSceneManager::getInstance()->getTopSceneStack();
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(preScene, ecTransitionType::Transition_Back), ecEventRun::RunNow);

        break;
    }
    case ecMethodId::Scene_Button_Back_To_Login:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSignIn, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_SignUp_Label_SignIn:
    {
        // Move back to SignIn scene
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSignIn, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward_Force), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Button_Account_Profile:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSAccountOptions, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Button_Support_Help_Profile:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSupportAndHelp, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Button_Edit_Phone:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSEditPhoneNumber, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Button_Edit_Name:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSEditName, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Forgot_PassWord:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSForgotPassWord, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Forgot_PassWord_First:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSForgotPassWord, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_SignIn_Label_SignUp:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSignUp, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Button_Log_Out_Profile:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSignIn, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Account_Button_PassWord:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSEditPassWord, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Home_MyCar_Pressed:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSMyCar, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Home_MyBooking_Pressed:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSCeneMyBooking, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_Home_Invoice_Pressed:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSSCeneInvoices, ecTransitionType::Transition), ecEventRun::RunNow);
        break;
    }
    case ecMethodId::Scene_MyCar_Button_New_Car_Pressed:
    {
        SCPSEventHandler::getInstance()->addEvent(ecReceiverId::Core, new TransitionEvent(ecSCPSScene::SCPSAddNewCar, ecTransitionType::Transition, ecTransitionSubType::Transition_Forward), ecEventRun::RunNow);
        break;
    }
    default:
        break;
    }

    return bRtn;
}
