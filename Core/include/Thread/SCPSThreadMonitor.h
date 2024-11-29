#pragma once
#include<pch.h>

using WORK_FUNC = std::function<void()>;

class WidgetBase;
class SCPSThreadMonitor;
class SCPSThread : public QThread
{
    friend class SCPSThreadMonitor;
public:
    SCPSThread(WORK_FUNC, const std::string& _threadId = "UNKNOWN");
    virtual ~SCPSThread() = default;

    std::string getThreadId();
    
protected:
    virtual void run() override;

private:
    std::string m_threadId;
    WORK_FUNC m_job;
    std::mutex m_lock;
    std::atomic<bool> m_bPauseFlag {false};
    std::atomic<bool> m_bStopFlag {false};
    std::condition_variable m_cv;
    bool m_active {false};
};

class SCPSThreadMonitor
{
public:
    ~SCPSThreadMonitor();
    static SCPSThreadMonitor* getInstance();
    void createThread(const std::string& _threadId, WORK_FUNC _job);
    void startThread(const std::string&);
    void destroyThread(const std::string&);
    void destroyAllThreads();
    SCPSThread* getThread(const std::string&);

public:
    void pause(const std::string&);
    void resume(const std::string&);
    void stop(const std::string&);
    bool isActive(const std::string&);

private:
    SCPSThreadMonitor() = default;
    static SCPSThreadMonitor* m_Instance;
    std::unordered_map<std::string, SCPSThread*> m_threads;
};
