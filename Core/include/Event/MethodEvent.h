#pragma once
#include<Event/EventBase.h>
#include<Common/SCPSDef.h>

class MethodEvent : public EventBase
{
public:
    MethodEvent(const ecMethodId& _id, const std::string& _objectName = "", const std::string& _keyword="", const int& _arg1=DWORD_MAX, const int& _arg2=DWORD_MAX);
    virtual ~MethodEvent() = default;

public:
    ecMethodId m_methodId;
    std::string m_objectName;
    std::string m_keyWord;
    int m_arg1;
    int m_arg2;
};
