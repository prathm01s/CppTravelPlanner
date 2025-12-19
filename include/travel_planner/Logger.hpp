#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <chrono>
#include <iomanip>

enum class LogLevel {
    INFO,
    WARNING,
    ERROR,
    DEBUG
};

class Logger {
private:
    std::ofstream logFile;
    std::mutex logMutex;
    
    Logger() {
        logFile.open("travel_system.log", std::ios::app);
    }

    ~Logger() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }

public:
    // Singleton access
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    // Delete copy/move
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void log(LogLevel level, const std::string& message) {
        std::lock_guard<std::mutex> lock(logMutex);
        
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        
        std::string levelStr;
        switch(level) {
            case LogLevel::INFO: levelStr = "[INFO]"; break;
            case LogLevel::WARNING: levelStr = "[WARN]"; break;
            case LogLevel::ERROR: levelStr = "[ERROR]"; break;
            case LogLevel::DEBUG: levelStr = "[DEBUG]"; break;
        }

        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S") 
           << " " << levelStr << " " << message;
        
        // Write to file
        if (logFile.is_open()) {
            logFile << ss.str() << std::endl;
        }
        
        // Optional: Write to console for Errors
        if (level == LogLevel::ERROR) {
            std::cerr << ss.str() << std::endl;
        }
    }
};

#define LOG_INFO(msg) Logger::getInstance().log(LogLevel::INFO, msg)
#define LOG_WARN(msg) Logger::getInstance().log(LogLevel::WARNING, msg)
#define LOG_ERROR(msg) Logger::getInstance().log(LogLevel::ERROR, msg)
#define LOG_DEBUG(msg) Logger::getInstance().log(LogLevel::DEBUG, msg)

#endif
