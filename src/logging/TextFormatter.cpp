#include "logging/TextFormatter.h"

#include <sstream>

std::string TextFormatter::format(
    const LogEvent& event
) const {
    std::string timestamp = event.timestamp;

    for (char& c : timestamp) {
        if (c == 'T') {
            c = ' ';
        }
    }

    std::ostringstream result;

    result << "[" << timestamp << "] "
           << "[" << event.level << "] "
           << "[" << event.source << "] "
           << event.message;

    return result.str();
}
