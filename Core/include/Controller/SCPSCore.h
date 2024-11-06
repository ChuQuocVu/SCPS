#pragma once
#include<pch.h>
#include<Event/SCPSEventReceiver.h>

class SCPSEventReceiver;
class SCPSMethod;
class MethodEvent;
class EventBase;
class SCPSCore : public SCPSEventReceiver
{
public:
    SCPSCore();
    ~SCPSCore() = default;

    virtual bool onInitialize();
    virtual void onUpdate();
    virtual void onFinalize();
    virtual void dispatchEvent(EventBase*) override;

protected:
    virtual void dispatchMethodEvent(MethodEvent* _methodEvent);
    SCPSMethod* m_pMethod;
};
