#pragma once

#include <memory>
#include <string>
#include <vector>

#include "command_center/CommandCenter.h"
#include "factories/ModuleFactory.h"

class LoggingProxy;

class StationMediator {
public:
    StationMediator(
        CommandCenter& center,
        std::shared_ptr<ModuleFactory> standardFactory,
        std::shared_ptr<ModuleFactory> advancedFactory
    );
    
    void activateModule(int index);
    void deactivateModule(int index);
    void moveModule(int from, int to);
    void repairModule(int index);
    void damageModule(int index, int amount = 20);
    
    void distributeEnergy(int index, int percent);
    bool requestEnergy(int index, double amount);

    void startResearch(int index);
    void buildModule(const std::string& type,
                     const std::string& name);

    void getStatus(int index = -1) const;

    void setLogger(std::shared_ptr<LoggingProxy> logger);
    CommandCenter& center() noexcept { return center_; }
private:
    Module* getModule(int index);

    CommandCenter& center_;

    std::shared_ptr<ModuleFactory> standardFactory_;
    std::shared_ptr<ModuleFactory> advancedFactory_;
    
    std::shared_ptr<LoggingProxy> logger_;

    std::vector<double> energyDistribution_;

    void log(
    const std::string& source,
    const std::string& message
    ) const;
};
