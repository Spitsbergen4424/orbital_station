#pragma once

#include "modules/Module.h"

// интерфейс окружения. модуль по ссылке, копировать не надо
class Environment {
public:
    virtual ~Environment() = default;

    virtual void applyEffect(Module& module) const = 0;
    virtual const char* getName() const noexcept = 0;
    // 0 = никакого влияния, для DeepSpace 1.5 это множитель энергии
    virtual double getEnergyModifier() const noexcept = 0;
    virtual double getDamageModifier() const noexcept = 0;
};
