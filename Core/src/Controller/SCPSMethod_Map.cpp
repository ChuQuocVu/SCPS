#include <Controller/SCPSMethod.h>
#include <Common/SCPSEnumDeclare.h>
#include <SCPS.h>
#include <SCPSSceneType.h>

bool SCPSMethod::scene_method(const ecMethodId &_methodId, WidgetBase *_object, const std::string &_objectName, const std::string &_keyword, const int &_arg1, const int &_arg2)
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
        SCPS::Scene::action((int)ecSceneActionID::Scene_SignIn_Button_Pressed);
        break;
    }
    default:
        break;
    }

    return bRtn;
}
