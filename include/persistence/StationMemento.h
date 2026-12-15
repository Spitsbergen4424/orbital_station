#pragma once

#include <string>
#include <vector>
#include "objects/ActiveEvent.h"

class CommandCenter;

struct ModuleData {
    int id = 0;
    std::string type;
    std::string name;
    int positionIndex = 0;
    int maxHealth = 100;
    int health = 100;
    int currentEnergy = 0;
    int baseEnergy = 0;
    int capacity = 0;
    int efficiency = 0;
    int state = 0;
    bool researchBlocked = false;
};

struct ResourcesData {
    double energy = 0.0;
    double oxygen = 0.0;
    int safetyLevel = 100;
    int radiationLevel = 0;
};

struct StationStateData {
    int maxModules = 0;
    int currentModules = 0;
    std::string environmentType;
    std::string saveTimestamp;
};

struct ActiveEventData {
    std::string type;
    int strength = 0;
    int remainingTime = 0;
    int affectedModuleId = -1;
};

struct EnvironmentData {
    std::string type;
    double energyModifier = 0.0;
    double damageModifier = 0.0;
};

// снимок, только значения без указателей
class StationMemento {
public:
    static StationMemento capture(const CommandCenter& center);
    void restore(CommandCenter& center) const;

    std::string serialize() const;
    static StationMemento deserialize(const std::string& data);

    const std::vector<ModuleData>& modulesData() const noexcept { return modulesData_; }
    const ResourcesData& resourcesData() const noexcept { return resourcesData_; }
    const StationStateData& stateData() const noexcept { return stateData_; }
    const std::vector<ActiveEventData>& activeEventsData() const noexcept { return activeEventsData_; }
    const EnvironmentData& environmentData() const noexcept { return environmentData_; }
    int version() const noexcept { return version_; }

private:
    int version_ = 1;
    std::vector<ModuleData> modulesData_;
    ResourcesData resourcesData_;
    StationStateData stateData_;
    std::vector<ActiveEventData> activeEventsData_;
    EnvironmentData environmentData_;
};
