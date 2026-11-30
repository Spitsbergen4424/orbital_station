#include "logging/JsonFormatter.h"

#include <nlohmann/json.hpp>

std::string JsonFormatter::format(
    const LogEvent& event
) const {
    nlohmann::json result;

    result["timestamp"] = event.timestamp;
    result["level"] = event.level;
    result["source"] = event.source;
    result["message"] = event.message;

    return result.dump();
}