#pragma once
#include <string>
#include "persistence/StationMemento.h"

class StationLoader {
public:
    StationMemento load(const std::string& filename) const;
};
