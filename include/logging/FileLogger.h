#pragma once

#include <fstream>
#include <string>

#include "logging/Logger.h"

class FileLogger : public Logger {
public:
    explicit FileLogger(const std::string& filename);

    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void write(const std::string& line) override;

private:
    std::ofstream file_;
};
