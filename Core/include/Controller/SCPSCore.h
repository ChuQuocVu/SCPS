#pragma once
#include<pch.h>
#include<Event/SCPSEventReceiver.h>

class SCPSEventReceiver;
class SCPSMethod;
class MethodEvent;
class TransitionEvent;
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
    virtual void dispatchTransitionEvent(TransitionEvent* _transitionEvent);
    std::stack<ecSCPSScene> m_sceneStack;
    std::queue<ecSCPSScene> m_queueScene;
    SCPSMethod* m_pMethod;
    std::mutex m_lock;
};
