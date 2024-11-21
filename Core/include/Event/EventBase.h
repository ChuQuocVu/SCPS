#pragma once
#include<pch.h>

enum class ecEventType
{
    None = -1,
    Method,
    Notify,
    Transition,

    MAX
};

class EventBase
{
public:
    virtual ~EventBase() = default;
    virtual std::string getName() {return m_name;}
    virtual ecEventType getType() {return m_type;}
    virtual bool isHandled() {return m_bHandled;}

protected:
    EventBase(const std::string& _name, const ecEventType& _type, const bool& _handled=false) :
        m_name(_name),
        m_type(_type)
    {
        // Do Nothing
    }

    std::string m_name;
    ecEventType m_type = ecEventType::None;
    bool m_bHandled = false;
};
