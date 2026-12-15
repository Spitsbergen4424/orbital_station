#include "command_center/CommandCenter.h"
#include "environment/EnvironmentProxy.h"
#include "modules/Module.h"
#include "persistence/StationMemento.h"

#include "logging/LoggingProxy.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <random>
#include <ostream>

CommandCenter::CommandCenter(double energy,double oxygen,int safetyLevel,std::size_t maxModules)
 : energy_(std::max(0.0,energy)), oxygen_(std::max(0.0,oxygen)), radiationLevel_(0), safetyLevel_(std::clamp(safetyLevel,0,100)), maxModules_(maxModules), modules_(maxModules) {
    if(maxModules==0) throw std::invalid_argument("CommandCenter: maxModules must be positive");
}
CommandCenter::CommandCenter(const CommandCenter& o)
 : energy_(o.energy_), oxygen_(o.oxygen_), radiationLevel_(o.radiationLevel_), safetyLevel_(o.safetyLevel_), maxModules_(o.maxModules_), modules_(o.modules_), currentEnvironment_(o.currentEnvironment_), typeRegistry_(o.typeRegistry_), logger_(o.logger_), activeEvents_(o.activeEvents_) { bindObservers(); }
CommandCenter& CommandCenter::operator=(const CommandCenter& o) {
    if(this!=&o) { unbindObservers(); energy_=o.energy_; oxygen_=o.oxygen_; radiationLevel_=o.radiationLevel_; safetyLevel_=o.safetyLevel_; maxModules_=o.maxModules_; modules_=o.modules_; currentEnvironment_=o.currentEnvironment_; typeRegistry_=o.typeRegistry_; pendingRemoval_.clear(); logger_=o.logger_; activeEvents_=o.activeEvents_; bindObservers(); }
    return *this;
}
CommandCenter::CommandCenter(CommandCenter&& o) noexcept
 : energy_(o.energy_), oxygen_(o.oxygen_), radiationLevel_(o.radiationLevel_), safetyLevel_(o.safetyLevel_), maxModules_(o.maxModules_), modules_(std::move(o.modules_)), currentEnvironment_(std::move(o.currentEnvironment_)), typeRegistry_(std::move(o.typeRegistry_)), pendingRemoval_(std::move(o.pendingRemoval_)), logger_(std::move(o.logger_)), activeEvents_(std::move(o.activeEvents_)) {
    for(auto& m:modules_) { m.unsubscribe(&o); m.subscribe(this); }
    o.pendingRemoval_.clear();
}
CommandCenter& CommandCenter::operator=(CommandCenter&& o) noexcept {
    if(this!=&o) { unbindObservers(); energy_=o.energy_; oxygen_=o.oxygen_; radiationLevel_=o.radiationLevel_; safetyLevel_=o.safetyLevel_; maxModules_=o.maxModules_; modules_=std::move(o.modules_); currentEnvironment_=std::move(o.currentEnvironment_); typeRegistry_=std::move(o.typeRegistry_); pendingRemoval_=std::move(o.pendingRemoval_); logger_=std::move(o.logger_); activeEvents_=std::move(o.activeEvents_); for(auto& m:modules_) {m.unsubscribe(&o);m.subscribe(this);} o.pendingRemoval_.clear(); }
    return *this;
}
CommandCenter::~CommandCenter(){ unbindObservers(); }
void CommandCenter::bindObservers(){ for(auto& m:modules_) m.subscribe(this); }
void CommandCenter::unbindObservers() noexcept { for(auto& m:modules_) m.unsubscribe(this); }
bool CommandCenter::addModule(std::unique_ptr<Module> module,int cost) {
    if(!module || modules_.size()>=maxModules_ || energy_<cost || cost<0) return false;
    auto info=typeRegistry_.getOrCreate(module->getType(),module->getDurability().getMaxValue(),module->getEnergyConsumption().getValue(),module->getEfficiency(),cost);
    module->setTypeInfo(std::move(info));

    std::string moduleType = module->getType();
    module->subscribe(this);

    int index = static_cast<int>(modules_.size());

    if(!modules_.addModule(std::move(module))) return false;
    energy_-=cost; 
    log("STATION","Добавлен модуль" + moduleType + ";  по индексу: " + std::to_string(index)); 
    return true;
}
bool CommandCenter::createModule(const ModuleFactory& factory, ModuleCategory category, const std::string& name, int cost) {
    std::unique_ptr<Module> module;
    switch(category) {
      case ModuleCategory::Residential: module=factory.createResidentialModule(name); break;
      case ModuleCategory::Energy: module=factory.createEnergyModule(name); break;
      case ModuleCategory::Research: module=factory.createResearchModule(name); break;
    }
    return addModule(std::move(module),cost);
}
bool CommandCenter::removeModule(int id){ if(auto* m=findModule(id)) m->unsubscribe(this); return modules_.removeById(id); }
Module* CommandCenter::findModule(int id) noexcept { return modules_.findById(id); }
void CommandCenter::setEnvironment(std::shared_ptr<Environment> env) {
    if(!env) throw std::invalid_argument("CommandCenter: environment is null");
    currentEnvironment_=std::make_shared<EnvironmentProxy>(std::move(env));
    log("STATION",std::string("Установлено окружение: ")+currentEnvironment_->getName());
}
void CommandCenter::applyCurrentEnvironment(){ if(!currentEnvironment_) {log("CENTER","Окружение не задано");return;} std::vector<int> ids; for(const auto& m:modules_) ids.push_back(m.getId()); for(int id:ids) if(auto* m=findModule(id)) currentEnvironment_->applyEffect(*m); flushPendingRemovals(); }
void CommandCenter::tick(){
    for(auto& m:modules_) {
        if(m.getState()!=ModuleState::On) continue;
        const double use=m.getEnergyConsumption().getValue();
        if(energy_>=use) { energy_-=use; m.notify({ModuleEventType::EnergyConsumed,m.getId(),static_cast<int>(use),std::chrono::system_clock::now()}); }
        else { m.deactivate(); log("CENTER","Недостаточно энергии: модуль "+m.getName()+" отключён"); }
        if(m.consumesOxygen()) oxygen_=std::max(0.0,oxygen_-1.0);
    }
    for (auto it = activeEvents_.begin(); it != activeEvents_.end();) {
        if (it->remainingTime > 0) --it->remainingTime;
        if (it->remainingTime <= 0) it = activeEvents_.erase(it);
        else ++it;
    }
    flushPendingRemovals();
}

void CommandCenter::onModuleEvent(
    const ModuleEvent& e
) {
    switch (e.type) {

        case ModuleEventType::Activated:
            log(
                "MODULE",
                "Модуль #" + std::to_string(e.moduleId) +
                " активирован"
            );
            break;

        case ModuleEventType::Deactivated:
            log(
                "MODULE",
                "Модуль #" + std::to_string(e.moduleId) +
                " отключён"
            );
            break;

        case ModuleEventType::Damaged:
            safetyLevel_ = std::max(
                0,
                safetyLevel_ - std::max(1, e.damage / 10)
            );

            LoggingProxy::globalLog(
                "MODULE:" + std::to_string(e.moduleId),
                "Модуль повреждён на " +
                std::to_string(e.damage),
                "WARNING"
            );
            break;

        case ModuleEventType::Destroyed:
            pendingRemoval_.insert(e.moduleId);

            LoggingProxy::globalLog(
                "MODULE:" + std::to_string(e.moduleId),
                "Критическое повреждение модуля",
                "ALERT"
            );
            break;

        case ModuleEventType::EnergyConsumed:
            log(
                "MODULE",
                "Модуль #" + std::to_string(e.moduleId) +
                " потребил " + std::to_string(e.damage) +
                " ед. энергии"
            );
            break;

        case ModuleEventType::Modified:
            log(
                "MODULE",
                "Характеристики модуля #" +
                std::to_string(e.moduleId) + " изменены"
            );
            break;
    }
}

void CommandCenter::flushPendingRemovals(){ for(int id:pendingRemoval_) modules_.removeById(id); pendingRemoval_.clear(); }
void CommandCenter::addResources(const ResourcePackage& r){ energy_=std::max(0.0,energy_+r.energy); oxygen_=std::max(0.0,oxygen_+r.oxygen); setSafetyLevel(safetyLevel_+r.safetyLevel); log("CENTER","Получены ресурсы: энергия +"+std::to_string(r.energy)+", кислород +"+std::to_string(r.oxygen)); }
void CommandCenter::addEnergy(double amount){ energy_=std::max(0.0,energy_+amount); }
void CommandCenter::consumeEnergy(double amount){ energy_=std::max(0.0,energy_-std::max(0.0,amount)); }
void CommandCenter::consumeOxygen(double amount){ oxygen_=std::max(0.0,oxygen_-std::max(0.0,amount)); }
void CommandCenter::increaseRadiation(int amount) noexcept { radiationLevel_=std::max(0,radiationLevel_+std::max(0,amount)); }
void CommandCenter::setSafetyLevel(int v) noexcept { safetyLevel_=std::clamp(v,0,100); }
void CommandCenter::teleportModule(Module& module){ int from=modules_.indexOf(module.getId()); if(from<0||modules_.size()<2)return; const auto to=(static_cast<std::size_t>(from)+1)%modules_.size(); modules_.moveModule(static_cast<std::size_t>(from),to); log("OBJECT","Модуль "+module.getName()+" телепортирован в другую секцию станции"); }
void CommandCenter::printStatistics() const { std::cout<<"\n[СТАТИСТИКА КОМАНДНОГО ЦЕНТРА]\nЭнергия: "<<energy_<<"\nКислород: "<<oxygen_<<"\nРадиация: "<<radiationLevel_<<"\nБезопасность: "<<safetyLevel_<<"/100\nМодули: "<<modules_.size()<<"/"<<maxModules_<<"\nОкружение: "<<(currentEnvironment_?currentEnvironment_->getName():"не задано")<<"\nАктивных событий: "<<activeEvents_.size()<<"\nFlyweight-типов: "<<typeRegistry_.size()<<"\n";
    for (const auto& event : activeEvents_) std::cout << "  " << event.type << ", сила " << event.strength << ", осталось " << event.remainingTime << " тиков\n";
}
StationMemento CommandCenter::createMemento() const {
    return StationMemento::capture(*this);
}

void CommandCenter::restore(const StationMemento& memento) {
    memento.restore(*this);
}

void CommandCenter::addActiveEvent(const ActiveEvent& event) {
    if (event.type.empty() || event.strength < 0 || event.remainingTime <= 0)
        throw std::invalid_argument("Некорректные параметры события");
    activeEvents_.push_back(event);
    log("OBJECT", "Добавлено активное событие: " + event.type);
}

void CommandCenter::replacePersistentState(Station&& station, double energy, double oxygen,
                                           int safety, int radiation,
                                           std::vector<ActiveEvent> events,
                                           std::shared_ptr<Environment> environment) {
    // сначала готовим всё что может кинуть исключение, и только потом меняем состояние
    ModuleTypeRegistry newRegistry = typeRegistry_;
    for (auto& module : station) {
        auto info = newRegistry.getOrCreate(module.getType(),
            module.getDurability().getMaxValue(), module.getBaseEnergyConsumption(),
            module.getEfficiency(), 0);
        module.setTypeInfo(std::move(info));
        module.subscribe(this);
    }
    std::shared_ptr<Environment> preparedEnvironment;
    if (environment) preparedEnvironment = std::make_shared<EnvironmentProxy>(std::move(environment));

    unbindObservers();
    modules_ = std::move(station);
    maxModules_ = modules_.getMaxModules();
    typeRegistry_ = std::move(newRegistry);
    energy_ = energy;
    oxygen_ = oxygen;
    safetyLevel_ = safety;
    radiationLevel_ = radiation;
    activeEvents_ = std::move(events);
    currentEnvironment_ = std::move(preparedEnvironment);
    pendingRemoval_.clear();

    for (auto& module : modules_) {
        module.notify({ModuleEventType::Modified, module.getId(), 0,
                       std::chrono::system_clock::now()});
    }
}

void CommandCenter::setLogger(std::shared_ptr<LoggingProxy> logger){ logger_=std::move(logger); if(logger_) LoggingProxy::setGlobal(logger_); }
void CommandCenter::log(
    const std::string& src,
    const std::string& msg
) const {
    LoggingProxy::globalLog(src, msg);
}

std::ostream& operator<<(
    std::ostream& out,
    const CommandCenter& center
) {
    out << "Command Center\n"
        << "Energy: " << center.energy() << "\n"
        << "Oxygen: " << center.oxygen() << "\n"
        << "Safety: " << center.safetyLevel() << "\n"
        << center.modules();

    return out;
}
