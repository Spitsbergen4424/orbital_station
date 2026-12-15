#pragma once

#include <memory>
#include <string>

#include "logging/Logger.h"
#include "logging/ILogFormatter.h"

class LoggingProxy : public Logger {
public:
    explicit LoggingProxy(
        std::shared_ptr<Logger> target
    );

    void write(const std::string& line) override;

    void log(const LogEvent& event);

    void setLogger(std::shared_ptr<Logger> logger);

    void setFormatter(
        std::unique_ptr<ILogFormatter> formatter
    );

    void setLoggerFromString(
        const std::string& type,
        const std::string& filename = ""
    );

    void setFormatterFromString(
        const std::string& type
    );

    static void setGlobal(
        std::shared_ptr<LoggingProxy> logger
    );

    static std::shared_ptr<LoggingProxy> getGlobal();

    static void globalLog(
        const std::string& source,
        const std::string& message,
        const std::string& level = "INFO"
    );

private:
    std::shared_ptr<Logger> currentLogger_;

    std::unique_ptr<ILogFormatter> formatter_;
};
