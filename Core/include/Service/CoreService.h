#pragma once
#include<Event/SCPSEventReceiver.h>

class MethodEvent;
class SCPSMethod;
class SCPSCoreService : public SCPSEventReceiver
{
public:
    SCPSCoreService() = default;
    virtual ~SCPSCoreService() = default;
    virtual bool onInitialize();
    virtual void onFinalize();
    virtual void onUpdate();
    virtual void dispatchEvent(EventBase* _event);

protected:
    virtual	void dispatchMethodEvent(MethodEvent* _methodEvent);
    SCPSMethod* m_pMethod;
};
