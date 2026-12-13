#pragma once
#include <string>
#include <fstream>
#include <chrono>
#include <mutex>
#include <iostream>

class Logger {
public:
    static Logger& instance();

    void init(const std::string& filename);
    void log(const std::string& message);

private:
    Logger() = default;
    std::ofstream logFile_;
    std::mutex mtx_;
    bool initialized_ = false;
};