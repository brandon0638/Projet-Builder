#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <mutex>

class Logger
{
public:
    Logger();
    ~Logger();
    
    void Log(const std::string& message);
    void LogError(const std::string& message);
    void LogSuccess(const std::string& message);
    std::string GetFullLog() const;
    void Clear();
    
private:
    mutable std::mutex m_mutex;
    std::string m_logContent;
};

#endif