#include "logging/LoggingProxy.h"

#include <iostream>
#include <stdexcept>
#include <utility>

#include "logging/ConsoleLogger.h"
#include "logging/FileLogger.h"
#include "logging/NullLogger.h"

#include "logging/TextFormatter.h"
#include "logging/JsonFormatter.h"
#include "logging/CsvFormatter.h"

namespace {
    std::shared_ptr<LoggingProxy> globalLogger;
}

LoggingProxy::LoggingProxy(
    std::shared_ptr<Logger> target
)
    : currentLogger_(std::move(target)),
      formatter_(std::make_unique<TextFormatter>()) {

    if (!currentLogger_) {
        throw std::invalid_argument("Logger не задан");
    }
}

void LoggingProxy::write(const std::string& line) {
    LogEvent event("INFO", "SYSTEM", line);
    log(event);
}

void LoggingProxy::log(const LogEvent& event) {
    if (!currentLogger_ || !formatter_) {
        return;
    }

    std::string formatted = formatter_->format(event);

    currentLogger_->write(formatted);
}

void LoggingProxy::setLogger(
    std::shared_ptr<Logger> logger
) {
    if (!logger) {
        throw std::invalid_argument("Logger не задан");
    }

    currentLogger_ = std::move(logger);
}

void LoggingProxy::setFormatter(
    std::unique_ptr<ILogFormatter> formatter
) {
    if (!formatter) {
        throw std::invalid_argument("Formatter не задан");
    }

    formatter_ = std::move(formatter);
}

void LoggingProxy::setLoggerFromString(
    const std::string& type,
    const std::string& filename
) {
    if (type == "console") {
        setLogger(std::make_shared<ConsoleLogger>());
    }
    else if (type == "file") {
        if (filename.empty()) {
            throw std::invalid_argument("Не задано имя файла");
        }

        setLogger(std::make_shared<FileLogger>(filename));
    }
    else if (type == "null") {
        setLogger(std::make_shared<NullLogger>());
    }
    else {
        throw std::invalid_argument("Неизвестный тип логгера");
    }
}

void LoggingProxy::setFormatterFromString(
    const std::string& type
) {
    if (type == "text") {
        setFormatter(std::make_unique<TextFormatter>());
    }
    else if (type == "json") {
        setFormatter(std::make_unique<JsonFormatter>());
    }
    else if (type == "csv") {
        setFormatter(std::make_unique<CsvFormatter>());
    }
    else {
        throw std::invalid_argument("Неизвестный формат");
    }
}

void LoggingProxy::setGlobal(
    std::shared_ptr<LoggingProxy> logger
) {
    globalLogger = std::move(logger);
}

std::shared_ptr<LoggingProxy> LoggingProxy::getGlobal() {
    return globalLogger;
}

void LoggingProxy::globalLog(
    const std::string& source,
    const std::string& message,
    const std::string& level
) {
    if (!globalLogger) {
        return;
    }

    LogEvent event(level, source, message);

    globalLogger->log(event);
}