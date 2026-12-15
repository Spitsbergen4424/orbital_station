#pragma once

#include "modules/Module.h"

// режим воздействия
enum class StrategyMode {
    DeepSpace,
    AsteroidField
};

// Strategy, выбирается по типу модуля
class InteractionStrategy {
public:
    virtual ~InteractionStrategy() = default;
    virtual void apply(Module& module) const = 0;
};
