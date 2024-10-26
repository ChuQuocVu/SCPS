#include<Timer/SCPSTimer.h>

SCPSTimer* SCPSTimer::m_instance = nullptr;

SCPSTimer* SCPSTimer::getInstance()
{
    if (!m_instance)
    {
        m_instance = new SCPSTimer();
    }

    return m_instance;
}
