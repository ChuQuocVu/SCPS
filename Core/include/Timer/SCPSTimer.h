#pragma once
#include<pch.h>

class SCPSTimer
{
public:
    virtual ~SCPSTimer() = default;
    static SCPSTimer* getInstance();
    QTimer m_timer;
protected:
    SCPSTimer() = default;
    static SCPSTimer* m_instance;
};
