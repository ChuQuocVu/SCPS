#include<SceneService.h>
#include<Event/SCPSEventHandler.h>
#include<Event/MethodEvent.h>
#include<Factory/Creator.h>
#include<Controller/SCPSMethod.h>
#include<SCPSSceneType.h>
#include<Common/SCPSDef.h>
#include<Common/SCPSEnumDeclare.h>

SceneService::SceneService() : ServiceBase()
{
    m_serviceId = ecServiceId::Scene;
}

bool SceneService::onInitialize()
{
    // Init Control

    return true;
}

void SceneService::onFinalize()
{
    if(!SCPSEventHandler::getInstance()->removeReceiver(this))
    {
        LOG_ERROR("Failed to unregister Screen from receiver list!");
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
    switch (actionID) {
    case ecSceneActionID::Scene_SignIn_Button_Pressed:
    {
        // Call to SceneControl
        LOG_INFO("Clicked on button: Sign-In");
        break;
    }
    default:
        break;
    }

    return bRtn;
}

void SceneService::dispatchEvent(EventBase* _event)
{
    if(!_event || ecEventType::None == _event->getType())
    {
        LOG_ERROR("Event is invalid");
        return;
    }
}
