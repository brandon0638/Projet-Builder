#include "Logger.h"
#include <ctime>
#include <sstream>
#include <iomanip>

Logger::Logger()
{
}

Logger::~Logger()
{
}

static std::string GetCurrentTime()
{
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%H:%M:%S");
    return oss.str();
}

void Logger::Log(const std::string& message)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::string timestamp = GetCurrentTime();
    m_logContent += "[" + timestamp + "] " + message + "\n";
}

void Logger::LogError(const std::string& message)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::string timestamp = GetCurrentTime();
    m_logContent += "[" + timestamp + "] [ERREUR] " + message + "\n";
}

void Logger::LogSuccess(const std::string& message)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::string timestamp = GetCurrentTime();
    m_logContent += "[" + timestamp + "] [SUCCES] " + message + "\n";
}

std::string Logger::GetFullLog() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_logContent;
}

void Logger::Clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_logContent.clear();
}