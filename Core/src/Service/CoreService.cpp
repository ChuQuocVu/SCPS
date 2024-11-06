#include<Service/CoreService.h>
#include<Event/SCPSEventHandler.h>
#include<Event/MethodEvent.h>
#include<Factory/Creator.h>
#include<Service/SCPSMethod.h>

SCPSCoreService::SCPSCoreService() : ServiceBase()
{   
    m_receiverId = ecReceiverId::Core;
    m_serviceId = ecServiceId::Core;
}

bool SCPSCoreService::onInitialize()
{
    if(!SCPSEventHandler::getInstance()->addReceiver(this))
    {
        LOG_ERROR("Failed to register Screen to receiver list");
        return false;
    }
    
    m_pMethod = new SCPSMethod();
    if (m_pMethod)
    {
        if (!m_pMethod->onInitialize())
        {
            LOG_ERROR("Failed to init SCPSMethod!");
            return false;
        }
    }
    else
    {
        LOG_ERROR("Failed to create SCPSMethod!");
        return false;
    }

    return true;
}

void SCPSCoreService::onFinalize()
{
    if(!SCPSEventHandler::getInstance()->removeReceiver(this))
    {
        LOG_ERROR("Failed to unregister Screen from receiver list!");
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
        LOG_ERROR("Event is invalid");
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
            LOG_ERROR("Failed to get MethodEvent!");
            return;
        }
        break;
    }
}

void SCPSCoreService::dispatchMethodEvent(MethodEvent* _methodEvent)
{
    if(_methodEvent)
    {
        m_pMethod->runMethod(_methodEvent->m_methodId,_methodEvent->m_object, _methodEvent->m_objectName, _methodEvent->m_keyWord, _methodEvent->m_arg1, _methodEvent->m_arg2);
    }
    else
    {
        LOG_ERROR("MethodEvent is invalid!");
    }
}
