#include "logging/LogEvent.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};

#ifdef _WIN32
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::ostringstream result;

    result << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");

    return result.str();
}

LogEvent::LogEvent(
    const std::string& level,
    const std::string& source,
    const std::string& message
)
    : timestamp(getCurrentTimestamp()),
      level(level),
      source(source),
      message(message) {
}
