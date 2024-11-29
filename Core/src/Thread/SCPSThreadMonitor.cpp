#include<Thread/SCPSThreadMonitor.h>
#include<Common/SCPSDef.h>

SCPSThread::SCPSThread(WORK_FUNC _job, const std::string& _threadId) :
    QThread(nullptr),
    m_job(_job),
    m_threadId(_threadId)
{

}

std::string SCPSThread::getThreadId()
{
    return m_threadId;
}

void SCPSThread::run()
{
    m_active = true;
    while(!m_bStopFlag)
    {
        std::unique_lock<std::mutex> lock(m_lock);
        // Hold this thread until m_bPauseFlag is false or m_bStopFlag is true
        m_cv.wait(lock, [this] {return !m_bPauseFlag || m_bStopFlag;});

        if (m_bStopFlag) break;

        // Run job that assign into thread
        m_job();

        // Execute thread main loop
        exec();
    }
    std::string msg = "Thread stopped: " + m_threadId;
    LOG_INFO(msg);
}

SCPSThreadMonitor::~SCPSThreadMonitor()
{
    destroyAllThreads();
    m_threads.clear();
    std::unordered_map<std::string, SCPSThread*>().swap(m_threads);
}

SCPSThreadMonitor* SCPSThreadMonitor::m_Instance = nullptr;
SCPSThreadMonitor* SCPSThreadMonitor::getInstance()
{
    if (!m_Instance)
    {
        m_Instance = new SCPSThreadMonitor();
    }

    return m_Instance;
}

void SCPSThreadMonitor::createThread(const std::string &_threadId, WORK_FUNC _job)
{
    if (m_threads.find(_threadId) != m_threads.end())
    {
        std::string msg = "Thread " + _threadId + " already exist!";
        LOG_WARNING(msg);
        return;
    }

    SCPSThread* pThread = new SCPSThread(_job, _threadId);
    if (pThread)
    {
        m_threads.emplace(_threadId, pThread);
        std::string msg = "Thread " + _threadId + " was created!";
        LOG_DEBUG(msg);
    }
    else
    {
        std::string msg = "Failed to create thread " + _threadId + "!";
        LOG_ERROR(msg);
    }
}

void SCPSThreadMonitor::startThread(const std::string& _threadId)
{
    if (m_threads.find(_threadId) == m_threads.end())
    {
        std::string msg = "Thread " + _threadId + " is not exists!";
        LOG_ERROR(msg);
        return;
    }

    if (m_threads[_threadId]->m_active)
    {
        std::string msg = "Thread " + _threadId + " already running!";
        LOG_WARNING(msg);
        return;
    }

    m_threads[_threadId]->start();
}

void SCPSThreadMonitor::destroyThread(const std::string& _threadId)
{
    if (m_threads.find(_threadId) == m_threads.end())
    {
        std::string msg = "Thread " + _threadId + " is not exists!";
        LOG_ERROR(msg);
        return;
    }

    if (m_threads[_threadId])
    {
        m_threads[_threadId]->m_bStopFlag = true;
    }

    // Wait thread is finished
    m_threads[_threadId]->wait();
    m_threads[_threadId]->quit();

    SCPS_FREE_MEMORY(m_threads[_threadId]);
    m_threads.erase(_threadId);
}

void SCPSThreadMonitor::destroyAllThreads()
{
    for (auto thr : m_threads)
    {
        this->destroyThread(thr.first);
    }
}

SCPSThread* SCPSThreadMonitor::getThread(const std::string& _threadId)
{
    if (m_threads.find(_threadId) == m_threads.end())
    {
        std::string msg = "Thread " + _threadId + " is not exists!";
        LOG_ERROR(msg);
        return nullptr;
    }

    return m_threads[_threadId];
}

bool SCPSThreadMonitor::isActive(const std::string& _threadId)
{
    return m_threads[_threadId]->m_active;
}

void SCPSThreadMonitor::pause(const std::string& _threadId)
{
    m_threads[_threadId]->m_bPauseFlag = true;
}

void SCPSThreadMonitor::resume(const std::string& _threadId)
{
    m_threads[_threadId]->m_bPauseFlag = false;
}

void SCPSThreadMonitor::stop(const std::string& _threadId)
{
    m_threads[_threadId]->m_bStopFlag = true;
}
