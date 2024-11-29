#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

using TIMEOUT_FUNC = std::function<void()>;

class Timer
{
public:
    Timer(const std::string& _id, const double& _interval, TIMEOUT_FUNC);
    ~Timer();
    QTimer* timer();
    bool isActive();
    void setInterval(const double&);
    void start();
    void stop();

private:
    std::string m_timerId;
    double m_interval;
    TIMEOUT_FUNC m_timeoutFunc;
    QTimer* m_timer {nullptr};
};

class SCPSTimerMonitor
{
public:
    ~SCPSTimerMonitor();
    static SCPSTimerMonitor* getInstance();
    void createTimer(const std::string&, const double&, TIMEOUT_FUNC);
    void startTimer(const std::string&);
    void stopTimer(const std::string&);
    void resetTimer(const std::string&, const double& _newInterval=DWORD_MAX);
    void destroyTimer(const std::string&);
    void destroyAllTimers();
    Timer* getTimer(const std::string&);

private:
    SCPSTimerMonitor() = default;
    static SCPSTimerMonitor* m_Instance;
    std::unordered_map<std::string, Timer*> m_timers;
};
