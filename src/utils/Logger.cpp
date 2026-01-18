#include "Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

Logger::Logger() {
    // Default log file in AppData
    wchar_t appDataPath[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appDataPath))) {
        std::wstring path(appDataPath);
        path += L"\\SmoothScrollApp\\app.log";
        logFile.open(path, std::ios::app);
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

Logger& Logger::GetInstance() {
    static Logger instance;
    return instance;
}

void Logger::Log(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex);
    
    std::string logEntry = GetCurrentTime() + " [" + GetLevelString(level) + "] " + message;
    
    // Write to file
    if (logFile.is_open()) {
        logFile << logEntry << std::endl;
    }
    
    // Write to console if enabled
    if (consoleEnabled) {
        OutputDebugStringA((logEntry + "\n").c_str());
    }
}

void Logger::SetLogFile(const std::string& filepath) {
    std::lock_guard<std::mutex> lock(logMutex);
    
    if (logFile.is_open()) {
        logFile.close();
    }
    
    logFile.open(filepath, std::ios::app);
}

void Logger::EnableConsole(bool enable) {
    consoleEnabled = enable;
}

std::string Logger::GetLevelString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARN: return "WARN";
        case LogLevel::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

std::string Logger::GetCurrentTime() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    
    return ss.str();
}