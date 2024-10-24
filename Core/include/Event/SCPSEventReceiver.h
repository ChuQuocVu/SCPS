#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>
#include<Event/EventBase.h>

class SCPSEventReceiver
{
public:
    SCPSEventReceiver(const ecReceiverId& _receiverId) : m_receiverId{_receiverId} {}
    virtual ~SCPSEventReceiver() = default;
    virtual void dispatchEvent(EventBase*) = 0;
    ecReceiverId getRecevierId() { return m_receiverId; }

protected:
    ecReceiverId m_receiverId;
};
