#pragma once
#include<pch.h>
#include<Event/EventBase.h>
#include<Common/SCPSDef.h>

class SCPSEventReceiver;
class SCPSEventDispatcher;
class SCPSEventHandler
{
public:
    static SCPSEventHandler* getInstance();
    virtual ~SCPSEventHandler() = default;
    virtual bool onInitialize();
    virtual void onFinalize();
    virtual void addEvent(const ecReceiverId&, EventBase*, const ecEventRun& _eventRun = ecEventRun::AddBack);
    virtual void dispatchEvent();
    virtual void clearEvent();
    virtual void getReceivers(const ecReceiverId&, std::list<SCPSEventReceiver*>&);
    virtual bool addReceiver(SCPSEventReceiver*);
    virtual bool removeReceiver(SCPSEventReceiver*);

private:
    SCPSEventHandler();
    static SCPSEventHandler* m_instance;
    SCPSEventDispatcher* m_dispatcher;
    std::list<SCPSEventReceiver*>  m_receivers;
    std::mutex m_eventLock;
};
