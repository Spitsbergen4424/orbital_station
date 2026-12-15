#include "logging/JsonFormatter.h"
#include <sstream>

namespace {
std::string escapeJson(const std::string& value) {
    std::ostringstream out;
    for (unsigned char c : value) {
        switch (c) {
            case '"': out << "\\\""; break;
            case '\\': out << "\\\\"; break;
            case '\n': out << "\\n"; break;
            case '\r': out << "\\r"; break;
            case '\t': out << "\\t"; break;
            default:
                if (c < 0x20) out << ' ';
                else out << static_cast<char>(c);
        }
    }
    return out.str();
}
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    out << "{\"timestamp\":\"" << escapeJson(event.timestamp)
        << "\",\"level\":\"" << escapeJson(event.level)
        << "\",\"source\":\"" << escapeJson(event.source)
        << "\",\"message\":\"" << escapeJson(event.message) << "\"}";
    return out.str();
}
