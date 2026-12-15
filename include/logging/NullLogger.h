#pragma once

#include "logging/Logger.h"

class NullLogger : public Logger {
public:
    void write(const std::string& line) override;
};
