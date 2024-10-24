#include<Service/CoreService.h>
#include<Event/SCPSEventHandler.h>
#include<Event/MethodEvent.h>
#include<Factory/Creator.h>

bool SCPSCoreService::onInitialize(ModBusSceneController* _externalSceneController)
{
    if(!ModBusEventHandler::getInstance()->addReceiver(this))
    {
        MODBUSLOG_ERROR("Failed to register ModBusScreen to receiver list");
        return false;
    }

    return true;
}

void SCPSCoreService::onFinalize()
{
    if(!ModBusEventHandler::getInstance()->removeReceiver(this))
    {
        MODBUSLOG_ERROR("Failed to unregister ModBusScreen from receiver list!");
    }
}

void SCPSCoreService::onUpdate()
{
    // Nothing to do at this moment
}

void SCPSCoreService::dispatchEvent(EventBase* _event)
{
    if(!_event || ecEventType::None == _event->getType())
    {
        MODBUSLOG_ERROR("Event is invalid");
        return;
    }

    switch(_event->getType())
    {
    case ecEventType::Method:
        MethodEvent* pMethodEvent = dynamic_cast<MethodEvent*>(_event);
        if(pMethodEvent)
        {
            dispatchMethodEvent(pMethodEvent);
        }
        else
        {
            MODBUSLOG_ERROR("Failed to get MethodEvent!");
            return;
        }
        break;
    }
}

void SCPSCoreService::dispatchMethodEvent(MethodEvent* _methodEvent)
{
    if(_methodEvent)
    {
        m_pModBusMethod->runMethod(_methodEvent->m_methodId, _methodEvent->m_objectName, _methodEvent->m_keyword, _methodEvent->m_arg1, _methodEvent->m_arg2);
    }
    else
    {
        MODBUSLOG_ERROR("MethodEvent is invalid!");
    }
}
