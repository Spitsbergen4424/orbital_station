#pragma once

#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(
        const std::string& level,
        const std::string& source,
        const std::string& message
    );

    static std::string getCurrentTimestamp();
};
