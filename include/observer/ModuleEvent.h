#pragma once
#include <chrono>
#include <string>

enum class ModuleEventType { Activated, Deactivated, Damaged, Destroyed, EnergyConsumed, Modified };

struct ModuleEvent {
    ModuleEventType type;
    int moduleId;
    int damage; // урон (а для EnergyConsumed - расход энергии, да, костыль)
    std::chrono::system_clock::time_point timestamp;
};
