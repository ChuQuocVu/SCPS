#include<Timer/SCPSTimerMonitor.h>

Timer::Timer(const std::string& _id, const double& _interval, TIMEOUT_FUNC _timeoutFunc) :
    m_timerId(_id),
    m_interval(_interval),
    m_timeoutFunc(_timeoutFunc)
{
    m_timer = new QTimer();
    m_timer->setInterval(_interval);
    //QObject::connect(m_timer, &QTimer::timeout, [this]() {m_timeoutFunc();});
    QObject::connect(m_timer, &QTimer::timeout, [this]() {m_timeoutFunc(); });
}

Timer::~Timer()
{
    if (m_timer->isActive())
    {
        m_timer->stop();
    }

    SCPS_FREE_MEMORY(m_timer)
}

bool Timer::isActive()
{
    if (m_timer)
    {
        return m_timer->isActive();
    }
    else
    {
        std::string msg = "Internal timer is null or invalid!";
        LOG_ERROR(msg);
        return false;
    }
}

void Timer::start()
{
    if (m_timer)
    {
        m_timer->start();
        std::string msg = "Timer " + m_timerId + " started -- Interval: " + std::to_string(m_interval);
        LOG_INFO(msg);
    }
    else
    {
        std::string msg = "Internal timer is null or invalid!";
        LOG_ERROR(msg);
    }
}

void Timer::stop()
{
    if (m_timer)
    {
        m_timer->stop();
        std::string msg = "Timer " + m_timerId + " stopped!";
        LOG_INFO(msg);
    }
    else
    {
        std::string msg = "Internal timer is null or invalid!";
        LOG_ERROR(msg);
    }
}

void Timer::setInterval(const double & _interval)
{
    if (m_timer)
    {
        if (!m_timer->isActive())
        {
            m_timer->setInterval(_interval);
        }
        else
        {
            std::string msg = "Timer " + m_timerId + " is running! Cannot set new interval!";
            LOG_WARNING(msg);
        }
    }
    else
    {
        std::string msg = "Internal timer is null or invalid!";
        LOG_ERROR(msg);
    }
}

QTimer* Timer::timer()
{
    return m_timer;
}

SCPSTimerMonitor* SCPSTimerMonitor::m_Instance = nullptr;
SCPSTimerMonitor* SCPSTimerMonitor::getInstance()
{
    if (!m_Instance)
    {
        m_Instance = new SCPSTimerMonitor();
    }

    return m_Instance;
}

SCPSTimerMonitor::~SCPSTimerMonitor()
{
    // Destroy and clean all timers in m_timers
    destroyAllTimers();
    m_timers.clear();
    std::unordered_map<std::string, Timer*>().swap(m_timers);
}

void SCPSTimerMonitor::createTimer(const std::string & _timerId, const double & _interval, TIMEOUT_FUNC _timeoutFunc)
{
    if (m_timers.find(_timerId) != m_timers.end())
    {
        std::string msg = "Timer " + _timerId + " already exist!";
        LOG_ERROR(msg);
        return;
    }

    Timer* pTimer = new Timer(_timerId, _interval, _timeoutFunc);
    if (pTimer)
    {
        m_timers.emplace(_timerId, pTimer);
        std::string msg = "Timer "  + _timerId + " has been created and added!";
        LOG_INFO(msg);
    }
    else
    {
        std::string msg = "Failed to create timer  "  + _timerId + "!";
        LOG_ERROR(msg);
    }
}

void SCPSTimerMonitor::startTimer(const std::string & _timerId)
{
    if (m_timers.find(_timerId) == m_timers.end())
    {
        std::string msg = "Timer " + _timerId + " is not exist!";
        LOG_ERROR(msg);
        return;
    }

    if (m_timers[_timerId]->isActive())
    {
        std::string msg = "Timer " + _timerId + " already running!";
        LOG_WARNING(msg);
        return;
    }

    m_timers[_timerId]->start();
}

void SCPSTimerMonitor::stopTimer(const std::string & _timerId)
{
    if (m_timers.find(_timerId) == m_timers.end())
    {
        std::string msg = "Timer " + _timerId + " is not exist!";
        LOG_ERROR(msg);
        return;
    }

    if (!m_timers[_timerId]->isActive())
    {
        std::string msg = "Timer " + _timerId + " is not running!";
        LOG_WARNING(msg);
        return;
    }

    m_timers[_timerId]->stop();
}

void SCPSTimerMonitor::resetTimer(const std::string & _timerId, const double &_newInterval)
{
    if (m_timers.find(_timerId) == m_timers.end())
    {
        std::string msg = "Timer " + _timerId + " is not exist!";
        LOG_ERROR(msg);
        return;
    }

    this->stopTimer(_timerId);

    // If new interval is valid -> Set new interval to specific timer
    if (_newInterval != DWORD_MAX)
    {
        m_timers[_timerId]->setInterval(_newInterval);
    }

    this->startTimer(_timerId);
}

void SCPSTimerMonitor::destroyTimer(const std::string & _timerId)
{
    if (m_timers.find(_timerId) == m_timers.end())
    {
        std::string msg = "Timer " + _timerId + " is not exist!";
        LOG_ERROR(msg);
        return;
    }

    this->stopTimer(_timerId);
    SCPS_FREE_MEMORY(m_timers[_timerId])
    m_timers.erase(_timerId);
}

void SCPSTimerMonitor::destroyAllTimers()
{
    for (auto timer : m_timers)
    {
        this->destroyTimer(timer.first);
    }
}

Timer* SCPSTimerMonitor::getTimer(const std::string& _timerId)
{
    Timer* pTimer = nullptr;
    if (m_timers.find(_timerId) != m_timers.end())
    {
        pTimer = m_timers[_timerId];
    }
    else
    {
        std::string msg = "Timer with Id: " + _timerId + " is not existed!";
        LOG_WARNING(msg);
    }

    return pTimer;
}
