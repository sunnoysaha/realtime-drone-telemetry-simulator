// Logger.cpp
#include "Logger.h"

Logger& Logger::instance() {
    static Logger inst;
    return inst;
}

void Logger::info(const std::string& msg) {
    std::lock_guard<std::mutex> lk(mtx_);
    std::cout << "[INFO] " << msg << std::endl;
}