#pragma once
#include<Event/SCPSEventReceiver.h>

class MethodEvent;
class SCPSMethod;
class ServiceBase : public SCPSEventReceiver
{
public:
    ServiceBase() : SCPSEventReceiver(ecReceiverId::None) { }
    virtual ~ServiceBase() = default;
    virtual bool onInitialize() = 0;
    virtual void onFinalize() = 0;
    virtual void onUpdate() = 0;
    virtual void dispatchEvent(EventBase* _event) = 0;
    virtual ecServiceId getServiceId() { return m_serviceId;}

protected:
    virtual	void dispatchMethodEvent(MethodEvent* _methodEvent) = 0;
    SCPSMethod* m_pMethod;
    ecServiceId m_serviceId;
};
