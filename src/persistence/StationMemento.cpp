#include "persistence/StationMemento.h"
#include <chrono>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <locale>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include "command_center/CommandCenter.h"
#include "modules/BiologyLab.h"
#include "modules/CrewCabin.h"
#include "modules/MedicalCabin.h"
#include "modules/PhysicsLab.h"
#include "modules/ReactorModule.h"
#include "modules/SolarModule.h"
#include "modules/ResearchModule.h"
#include "environment/EarthOrbit.h"
#include "environment/DeepSpace.h"
#include "environment/AsteroidField.h"

namespace {
std::unique_ptr<Module> makeModule(const ModuleData& d) {
    if (d.type == "BiologyLab") return std::make_unique<BiologyLab>(d.name,d.maxHealth,d.baseEnergy,d.capacity,d.efficiency);
    if (d.type == "CrewCabin") return std::make_unique<CrewCabin>(d.name,d.maxHealth,d.baseEnergy,d.capacity,d.efficiency);
    if (d.type == "MedicalCabin") return std::make_unique<MedicalCabin>(d.name,d.maxHealth,d.baseEnergy,d.capacity,d.efficiency);
    if (d.type == "PhysicsLab") return std::make_unique<PhysicsLab>(d.name,d.maxHealth,d.baseEnergy,d.capacity,d.efficiency);
    if (d.type == "ReactorModule") return std::make_unique<ReactorModule>(d.name,d.maxHealth,d.baseEnergy,d.capacity,d.efficiency);
    if (d.type == "SolarModule") return std::make_unique<SolarModule>(d.name,d.maxHealth,d.baseEnergy,d.capacity,d.efficiency);
    throw std::runtime_error("Неизвестный тип модуля: " + d.type);
}
std::shared_ptr<Environment> makeEnvironment(const std::string& type) {
    if (type.empty()) return {};
    if (type == "Орбита Земли") return std::make_shared<EarthOrbit>();
    if (type == "Глубокий космос") return std::make_shared<DeepSpace>();
    if (type == "Астероидное поле") return std::make_shared<AsteroidField>();
    throw std::runtime_error("Неизвестное окружение: " + type);
}
void require(bool ok, const std::string& message) {
    if (!ok) throw std::runtime_error("Некорректный файл сохранения: " + message);
}
}

StationMemento StationMemento::capture(const CommandCenter& center) {
    StationMemento m;
    m.resourcesData_ = {center.energy(), center.oxygen(), center.safetyLevel(), center.radiationLevel()};
    m.stateData_.maxModules = static_cast<int>(center.maxModules());
    m.stateData_.currentModules = static_cast<int>(center.moduleCount());
    m.stateData_.saveTimestamp = std::to_string(static_cast<long long>(std::chrono::system_clock::to_time_t(std::chrono::system_clock::now())));
    if (const auto* env = center.currentEnvironment()) {
        m.stateData_.environmentType = env->getName();
        m.environmentData_ = {env->getName(), env->getEnergyModifier(), env->getDamageModifier()};
    }
    int position = 0;
    for (const Module& module : center.modules()) {
        ModuleData d;
        d.id = module.getId(); d.type = module.getType(); d.name = module.getName();
        d.positionIndex = position++; d.maxHealth = module.getDurability().getMaxValue();
        d.health = module.getDurability().getValue();
        d.currentEnergy = module.getEnergyConsumption().getValue();
        d.baseEnergy = module.getBaseEnergyConsumption(); d.capacity = module.getCapacity().getValue();
        d.efficiency = module.getEfficiency(); d.state = static_cast<int>(module.getState());
        if (const auto* r = dynamic_cast<const ResearchModule*>(&module)) d.researchBlocked = r->isResearchBlocked();
        m.modulesData_.push_back(std::move(d));
    }
    for (const auto& e : center.activeEvents())
        m.activeEventsData_.push_back({e.type,e.strength,e.remainingTime,e.affectedModuleId});
    return m;
}

void StationMemento::restore(CommandCenter& center) const {
    Station replacement(static_cast<std::size_t>(stateData_.maxModules));
    for (const auto& d : modulesData_) {
        auto module = makeModule(d);
        module->restorePersistentState(d.id,d.health,d.currentEnergy,d.baseEnergy,d.capacity,d.efficiency,static_cast<ModuleState>(d.state));
        if (auto* r = dynamic_cast<ResearchModule*>(module.get())) r->setResearchBlocked(d.researchBlocked);
        if (!replacement.addModule(std::move(module))) throw std::runtime_error("Не удалось восстановить модуль");
    }
    std::vector<ActiveEvent> events;
    events.reserve(activeEventsData_.size());
    for (const auto& e : activeEventsData_) events.push_back({e.type,e.strength,e.remainingTime,e.affectedModuleId});
    auto environment = makeEnvironment(environmentData_.type);
    center.replacePersistentState(std::move(replacement),resourcesData_.energy,resourcesData_.oxygen,
        resourcesData_.safetyLevel,resourcesData_.radiationLevel,std::move(events),std::move(environment));
}

std::string StationMemento::serialize() const {
    std::ostringstream out; out.imbue(std::locale::classic()); out << std::setprecision(17);
    out << "RESOURCES " << resourcesData_.energy << ' ' << resourcesData_.oxygen << ' ' << resourcesData_.safetyLevel << ' ' << resourcesData_.radiationLevel << '\n';
    out << "STATE " << stateData_.maxModules << ' ' << stateData_.currentModules << ' ' << std::quoted(stateData_.environmentType) << ' ' << std::quoted(stateData_.saveTimestamp) << '\n';
    out << "ENVIRONMENT " << std::quoted(environmentData_.type) << ' ' << environmentData_.energyModifier << ' ' << environmentData_.damageModifier << '\n';
    out << "MODULES " << modulesData_.size() << '\n';
    for (const auto& d : modulesData_)
        out << "MODULE " << d.id << ' ' << std::quoted(d.type) << ' ' << std::quoted(d.name) << ' ' << d.positionIndex << ' ' << d.maxHealth << ' ' << d.health << ' ' << d.currentEnergy << ' ' << d.baseEnergy << ' ' << d.capacity << ' ' << d.efficiency << ' ' << d.state << ' ' << (d.researchBlocked?1:0) << '\n';
    out << "EVENTS " << activeEventsData_.size() << '\n';
    for (const auto& e : activeEventsData_) out << "EVENT " << std::quoted(e.type) << ' ' << e.strength << ' ' << e.remainingTime << ' ' << e.affectedModuleId << '\n';
    return out.str();
}

StationMemento StationMemento::deserialize(const std::string& data) {
    StationMemento m; std::istringstream in(data); in.imbue(std::locale::classic());
    std::string tag; std::size_t moduleCount=0, eventCount=0;
    require(bool(in>>tag) && tag=="RESOURCES","нет RESOURCES");
    require(bool(in>>m.resourcesData_.energy>>m.resourcesData_.oxygen>>m.resourcesData_.safetyLevel>>m.resourcesData_.radiationLevel),"ошибка RESOURCES");
    require(bool(in>>tag) && tag=="STATE","нет STATE");
    require(bool(in>>m.stateData_.maxModules>>m.stateData_.currentModules>>std::quoted(m.stateData_.environmentType)>>std::quoted(m.stateData_.saveTimestamp)),"ошибка STATE");
    require(bool(in>>tag) && tag=="ENVIRONMENT","нет ENVIRONMENT");
    require(bool(in>>std::quoted(m.environmentData_.type)>>m.environmentData_.energyModifier>>m.environmentData_.damageModifier),"ошибка ENVIRONMENT");
    require(bool(in>>tag>>moduleCount) && tag=="MODULES" && moduleCount<=10000,"ошибка MODULES");
    std::set<int> ids, positions;
    for (std::size_t i=0;i<moduleCount;++i) {
        ModuleData d; int blocked=0;
        require(bool(in>>tag) && tag=="MODULE","нет MODULE");
        require(bool(in>>d.id>>std::quoted(d.type)>>std::quoted(d.name)>>d.positionIndex>>d.maxHealth>>d.health>>d.currentEnergy>>d.baseEnergy>>d.capacity>>d.efficiency>>d.state>>blocked),"ошибка MODULE");
        require(blocked==0||blocked==1,"неверный researchBlocked"); d.researchBlocked=blocked!=0;
        require(d.id>0 && ids.insert(d.id).second,"повторный или неположительный ID");
        require(d.positionIndex==static_cast<int>(i) && positions.insert(d.positionIndex).second,"позиции должны совпадать с порядком модулей");
        require(d.maxHealth>0 && d.health>=0 && d.health<=d.maxHealth,"неверная прочность");
        require(d.currentEnergy>=0 && d.baseEnergy>=0 && d.capacity>=0,"отрицательные характеристики");
        require(d.efficiency>=0 && d.efficiency<=100 && d.state>=0 && d.state<=3,"неверное состояние/эффективность");
        require(!d.type.empty(),"пустой тип");
        const bool known = d.type=="BiologyLab"||d.type=="CrewCabin"||d.type=="MedicalCabin"||d.type=="PhysicsLab"||d.type=="ReactorModule"||d.type=="SolarModule";
        require(known,"неизвестный тип модуля");
        require(!d.researchBlocked || d.type=="BiologyLab" || d.type=="PhysicsLab","researchBlocked задан не исследовательскому модулю");
        m.modulesData_.push_back(std::move(d));
    }
    require(bool(in>>tag>>eventCount) && tag=="EVENTS" && eventCount<=10000,"ошибка EVENTS");
    for (std::size_t i=0;i<eventCount;++i) {
        ActiveEventData e; require(bool(in>>tag) && tag=="EVENT","нет EVENT");
        require(bool(in>>std::quoted(e.type)>>e.strength>>e.remainingTime>>e.affectedModuleId),"ошибка EVENT");
        require((e.type=="solar_storm"||e.type=="meteor_shower"||e.type=="cargo_container"||e.type=="space_anomaly")&&e.strength>=0&&e.remainingTime>0&&e.affectedModuleId>=-1,"неверные параметры события");
        require(e.affectedModuleId==-1 || ids.count(e.affectedModuleId)!=0,"событие ссылается на отсутствующий модуль");
        m.activeEventsData_.push_back(std::move(e));
    }
    require(m.stateData_.maxModules>0 && m.stateData_.maxModules<=10000 && m.stateData_.currentModules==static_cast<int>(moduleCount),"неверное количество модулей");
    require(moduleCount<=static_cast<std::size_t>(m.stateData_.maxModules),"превышен лимит модулей");
    for (std::size_t i=0;i<moduleCount;++i) require(positions.count(static_cast<int>(i))!=0,"индексы позиций должны быть последовательными");
    require(std::isfinite(m.resourcesData_.energy)&&m.resourcesData_.energy>=0&&std::isfinite(m.resourcesData_.oxygen)&&m.resourcesData_.oxygen>=0,"неверные ресурсы");
    require(m.resourcesData_.safetyLevel>=0&&m.resourcesData_.safetyLevel<=100&&m.resourcesData_.radiationLevel>=0,"неверные показатели безопасности");
    require(std::isfinite(m.environmentData_.energyModifier)&&m.environmentData_.energyModifier>=0&&std::isfinite(m.environmentData_.damageModifier)&&m.environmentData_.damageModifier>=0,"неверные параметры окружения");
    require(m.environmentData_.type==m.stateData_.environmentType,"окружение в разделах не совпадает");
    auto checkedEnvironment = makeEnvironment(m.environmentData_.type);
    if (checkedEnvironment) {
        require(std::abs(checkedEnvironment->getEnergyModifier()-m.environmentData_.energyModifier)<1e-9 &&
                std::abs(checkedEnvironment->getDamageModifier()-m.environmentData_.damageModifier)<1e-9,
                "модификаторы не соответствуют типу окружения");
    } else {
        require(m.environmentData_.energyModifier==0.0 && m.environmentData_.damageModifier==0.0,
                "модификаторы заданы без окружения");
    }
    in>>std::ws; require(in.eof(),"лишние данные в конце файла");
    return m;
}
