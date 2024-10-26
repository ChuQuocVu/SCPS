#pragma once
#include<pch.h>
#include<Event/SCPSEventReceiver.h>
#include<Event/SCPSEventHandler.h>

class SCPSEventDispatcher
{
public:
    friend class SCPSEventReceiver;
    friend class SCPSEventHandler;
    struct EventCommand
    {
        ecReceiverId m_receiverId;
        EventBase* m_event;
        EventCommand(const ecReceiverId& _receiverId, EventBase* _event)
        {
            m_receiverId = _receiverId;
            m_event = _event;
        }
    };
    virtual ~SCPSEventDispatcher() = default;
    virtual bool onInitialize();
    virtual void onFinalize();
    virtual void clearEvent();
    virtual void addEvent(const ecReceiverId&, EventBase*, const ecEventRun& _eventRun = ecEventRun::AddBack);
    virtual void dispatchEvent();
    virtual bool checkEventList(const ecReceiverId&, const ecEventType&, const int&);

protected:
    SCPSEventDispatcher();

    std::list<EventCommand> m_eventCommands;
    std::list<EventCommand> m_playingCommands;
    std::mutex m_lock;
};
