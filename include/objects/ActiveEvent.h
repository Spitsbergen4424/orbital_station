#pragma once
#include <string>

// описание события для сохранения (без указателей)
struct ActiveEvent {
    std::string type;
    int strength = 0;
    int remainingTime = 0;
    int affectedModuleId = -1;
};
