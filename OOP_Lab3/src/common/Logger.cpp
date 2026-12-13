#include "common/Logger.h"

Logger& Logger::instance() {
    static Logger logger;
    return logger;
}

void Logger::init(const std::string& filename) {
    std::lock_guard<std::mutex> lock(mtx_);
    logFile_.open(filename, std::ios::app);
    if (!logFile_.is_open()) {
        std::cerr << "[LOGGER ERROR] Не удалось открыть файл лога: " << filename << "\n";
    }
    else {
        initialized_ = true;
    }
}

void Logger::log(const std::string& message) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (initialized_ && logFile_.is_open()) {
        logFile_ << message << "\n";
        logFile_.flush();
    }
    std::cout << message << "\n";
}