#pragma once
#include<Event/SCPSEventReceiver.h>
#include<Event/SCPSEventHandler.h>

class MethodEvent;
class SCPSMethod;
class ServiceBase : public SCPSEventReceiver
{
public:
    ServiceBase() : SCPSEventReceiver(ecReceiverId::Service)
    {
        SCPSEventHandler::getInstance()->addReceiver(this);
    }
    virtual ~ServiceBase()
    {
        SCPSEventHandler::getInstance()->removeReceiver(this);
    }
    virtual bool onInitialize() = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;
    virtual void dispatchEvent(EventBase* _event) = 0;
    virtual bool action(const int& _actionID, const int& _arg1 = -1) = 0;
    virtual ecServiceId getServiceId() { return m_serviceId;}

protected:
    ecServiceId m_serviceId;
};
