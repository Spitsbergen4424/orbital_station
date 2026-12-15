#pragma once
#include <string>
class CommandCenter;

class StationSaver {
public:
    void save(const CommandCenter& center, const std::string& filename) const;
};
