#include <Controller/SCPSMethod.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSDef.h>
#include <Common/SCPSShareData.h>
#include <SCPS.h>
#include <SCPSCommonType.h>
#include <SCPSSceneType.h>
#include <Component/SCPSTextField.h>
#include<Controller/SCPSSceneManager.h>

bool SCPSMethod::common_method(const ecMethodId& _methodId, WidgetBase* _object, const std::string& _objectName, const std::string& _keyword, const int& _arg1, const int& _arg2)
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
        SCPSTextField* pTextField = dynamic_cast<SCPSTextField*>(_object->getParent());
        if (pTextField)
        {
            // Set display mode to Normal Mode
            pTextField->setEchoMode(QLineEdit::Normal);
            // Hide "Show password" button
            _object->toWidgetInterface()->setVisible(false);

            // Show "Hide password" button
            WidgetBase* pHidePasswordButton = pTextField->getChild(ID_ICON_HIDE_PASSWORD);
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
        SCPSTextField* pTextField = dynamic_cast<SCPSTextField*>(_object->getParent());
        if (pTextField)
        {
            // Set display mode to Password Mode
            pTextField->setEchoMode(QLineEdit::Password);
            // Hide "Hide password" button
            _object->toWidgetInterface()->setVisible(false);

            // Show "Show password" button
            WidgetBase* pHidePasswordButton = pTextField->getChild(ID_ICON_SHOW_PASSWORD);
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
        
        if (preScene == ecSCPSScene::None)
        {
            LOG_ERROR("There is no previous display of empty stack");
            bRtn = false;
        }
        else
        {
            SCPSSceneManager::getInstance()->switchToScene(preScene);
        }
    }
    default:
        break;
    }

    return bRtn;
}
