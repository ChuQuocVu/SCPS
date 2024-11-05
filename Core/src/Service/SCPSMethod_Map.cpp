#include<Service/SCPSMethod.h>
#include<Common/SCPSEnumDeclare.h>
#include<Component/SCPSTextField.h>
#include<Component/SCPSFrame.h>
#include<Component/SCPSLabel.h>
#include<Common/SCPSDef.h>
#include<Controller/SCPSAppController.h>

bool SCPSMethod::scene_method(const ecMethodId& _methodId, WidgetBase*_object, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2)
{
    // All methodIds related to Scene will be implemented here!
    std::string methodMsg = "-- scene_method -- Trigger MethodId: " + SCPSEnumDeclare::getInstance()->convertToMethodString(_methodId);

    bool bRtn = false;
    switch (_methodId)
    {
    case ecMethodId::Scene_Global_Next_Button_Pressed:
    {
        // Implement logic here...

        break;
    }
    case ecMethodId::Scene_SignIn_Button_Pressed:
    {
        LOG_INFO(std::string("Clicked on button: " + SCPSEnumDeclare::getInstance()->convertToMethodString(_methodId)).c_str());
        WidgetBase* m_parent = _object->getParent();
        SCPSTextField* ptextField = dynamic_cast<SCPSTextField*>(m_parent->getChild("textField-enter-your-password"));
        ptextField->setStyleSheet("QLineEdit {"
            "border: 1px solid red;"
            "}");
        
        SCPSLabel* forgotpassword = dynamic_cast<SCPSLabel*>(m_parent->getChild("label-forgot-password"));
        SCPSLabel* showForgotPwTrue = dynamic_cast<SCPSLabel*>(m_parent->getChild("label-forgot-password-true"));
        SCPSLabel* showNotiIncorrect = dynamic_cast<SCPSLabel*>(m_parent->getChild("label-noti-incorrect"));

        forgotpassword->setVisible(false);
        showForgotPwTrue->setVisible(true);
        showNotiIncorrect->setVisible(true);
        break;
    }
    case ecMethodId::Scene_Show_PassWord:
    {
        WidgetBase *parent = _object->getParent();
        SCPSTextField * ptextField = dynamic_cast<SCPSTextField*>(parent->toWidgetInterface());
        ptextField->setType();

        SCPSFrame* showPassWordButton = dynamic_cast<SCPSFrame*>(parent->getChild("show-password"));
        SCPSFrame* hidePassWordButton = dynamic_cast<SCPSFrame*>(parent->getChild("hide-password"));

        showPassWordButton->setVisible(false);
        hidePassWordButton->setVisible(true);
        
        break;
    }
    case ecMethodId::Scene_Hide_PassWord:
    {

        WidgetBase *parent = _object->getParent();
        SCPSTextField * ptextField = dynamic_cast<SCPSTextField*>(parent->toWidgetInterface());
        ptextField->setType();

        SCPSFrame* showPassWordButton = dynamic_cast<SCPSFrame*>(parent->getChild("show-password"));
        SCPSFrame* hidePassWordButton = dynamic_cast<SCPSFrame*>(parent->getChild("hide-password"));

        showPassWordButton->setVisible(true);
        hidePassWordButton->setVisible(false);

        break;
    }
    case ecMethodId::Scene_Arrow_Left_Button:
    {   
        WidgetBase* parent = _object->getParent();
        if (parent->getId() == "scene-reset-password")
        {
            SCPSAppController::getInstance()->switchToScene(ecSCPSScene::SCPSForgotPassWord);
        }
        else
        {
            SCPSAppController::getInstance()->switchToScene(ecSCPSScene::SCPSSignIn);
        }  
        break;
    }
    case ecMethodId::Scene_Button_Account_Profile:
    {
        qDebug() << "Account profile";
        break;
    }
    case ecMethodId::Scene_Button_Support_Help_Profile:
    {
        qDebug() << "Sp profile";
        break;
    }
    case ecMethodId::Scene_Button_Log_Out_Profile:
    {
        qDebug() << "Log out profile";
        break;
    }
    default:
        break;
    }

    return bRtn;
}
