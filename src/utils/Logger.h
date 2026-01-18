#pragma once
#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <windows.h>

enum class LogLevel {
    DEBUG,
    INFO,
    WARN,
    ERROR
};

class Logger {
public:
    static Logger& GetInstance();
    
    void Log(LogLevel level, const std::string& message);
    void SetLogFile(const std::string& filepath);
    void EnableConsole(bool enable);
    
private:
    Logger();
    ~Logger();
    
    std::ofstream logFile;
    std::mutex logMutex;
    bool consoleEnabled = false;
    std::string GetLevelString(LogLevel level);
    std::string GetCurrentTime();
};

// Macros for easier logging
#define LOG_DEBUG(msg) Logger::GetInstance().Log(LogLevel::DEBUG, msg)
#define LOG_INFO(msg) Logger::GetInstance().Log(LogLevel::INFO, msg)
#define LOG_WARN(msg) Logger::GetInstance().Log(LogLevel::WARN, msg)
#define LOG_ERROR(msg) Logger::GetInstance().Log(LogLevel::ERROR, msg)

#endif // LOGGER_H