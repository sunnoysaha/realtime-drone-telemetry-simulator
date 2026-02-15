// Logger.h
#pragma once
#include <mutex>
#include <string>
#include <iostream>

class Logger {
public:
    static Logger& instance();
    void info(const std::string& msg);

private:
    Logger() = default;
    std::mutex mtx_;
};