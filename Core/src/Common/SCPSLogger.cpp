#include<Common/SCPSLogger.h>
#include<spdlog/spdlog.h>
#include<spdlog/common.h>


std::shared_ptr<spdlog::logger> SCPSLogger::pSCPSLogger = NULL;
SCPSLogger* SCPSLogger::m_pInstance = NULL;

SCPSLogger::SCPSLogger()
{

}

SCPSLogger* SCPSLogger::getInstance()
{
    if (!m_pInstance)
    {
        m_pInstance = new SCPSLogger();
    }
    return m_pInstance;
}

bool SCPSLogger::onInitialize()
{
    spdlog::set_pattern("%^[%H:%M:%S] [%!:%#] [%n] [thread %t] %v%$");
    pSCPSLogger = spdlog::stdout_color_mt("SCPSLogger");
    pSCPSLogger->set_level(spdlog::level::trace);
    return true;
}

void SCPSLogger::logEvent(const std::string& message)
{
    std::cout << message << std::endl;
}
