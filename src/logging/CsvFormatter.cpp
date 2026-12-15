#include "logging/CsvFormatter.h"

#include <sstream>

namespace {

std::string clean(std::string value) {
    for (char& c : value) {
        if (c == ';' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }

    return value;
}

}

std::string CsvFormatter::format(
    const LogEvent& event
) const {
    std::string timestamp = event.timestamp;

    for (char& c : timestamp) {
        if (c == 'T') {
            c = ' ';
        }
    }

    std::ostringstream result;

    result << timestamp << ";"
           << clean(event.level) << ";"
           << clean(event.source) << ";"
           << clean(event.message);

    return result.str();
}
