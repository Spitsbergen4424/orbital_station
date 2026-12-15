#pragma once
#include <string>

// Flyweight - общие данные по типу модуля, чтобы не хранить в каждом
struct ModuleTypeInfo {
    int maxHealth;
    int baseEnergyConsumption;
    int baseEfficiency;
    int cost;
    std::string type;
};
