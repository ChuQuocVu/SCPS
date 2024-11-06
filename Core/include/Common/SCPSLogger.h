#pragma once
#include<spdlog/fmt/ostr.h>
#include<spdlog/sinks/stdout_color_sinks.h>
#include<pch.h>

class SCPSLogger {
	public:
		virtual ~SCPSLogger() = default;
		static SCPSLogger* getInstance();
		static bool onInitialize();
		static std::shared_ptr<spdlog::logger> GetSCPSLogger() { return pSCPSLogger; }
		static void logEvent(const std::string& message);
	private:
		SCPSLogger();
		static std::shared_ptr<spdlog::logger> pSCPSLogger;
		static SCPSLogger* m_pInstance;
};


#define COMMON_LOG(logger, level, ...) (logger)->log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, level, __VA_ARGS__)

#define SCPSLOG_TRACE(...) COMMON_LOG(SCPSLogger::GetSCPSLogger(), spdlog::level::trace, __VA_ARGS__)
#define SCPSLOG_INFO(...) COMMON_LOG(SCPSLogger::GetSCPSLogger(), spdlog::level::info, __VA_ARGS__)
#define SCPSLOG_DEBUG(...) COMMON_LOG(SCPSLogger::GetSCPSLogger(), spdlog::level::debug, __VA_ARGS__)
#define SCPSLOG_WARNING(...) COMMON_LOG(SCPSLogger::GetSCPSLogger(), spdlog::level::warn, __VA_ARGS__)
#define SCPSLOG_ERROR(...) COMMON_LOG(SCPSLogger::GetSCPSLogger(), spdlog::level::err, __VA_ARGS__)
#define SCPSLOG_CRITICAL(...) COMMON_LOG(SCPSLogger::GetSCPSLogger(), spdlog::level::critical, __VA_ARGS__)

