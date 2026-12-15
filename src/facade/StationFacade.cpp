#include "facade/StationFacade.h"
#include "handlers/Handler.h"
#include "logging/LoggingProxy.h"
#include "objects/ActiveEvent.h"

#include <iostream>

StationFacade::~StationFacade() = default;

StationFacade::StationFacade(std::shared_ptr<StationMediator> mediator)
    : mediator_(mediator), logger_(LoggingProxy::getGlobal()) {
    createHandlers();
}

void StationFacade::executeCommand(std::unique_ptr<Command> command) {
    if (command) command->execute();
}

void StationFacade::activateModule(int index) {
    executeCommand(std::make_unique<ActivateModuleCommand>(mediator_, index));
}

void StationFacade::deactivateModule(int index) {
    executeCommand(std::make_unique<DeactivateModuleCommand>(mediator_, index));
}

void StationFacade::moveModule(int from, int to) {
    executeCommand(std::make_unique<MoveModuleCommand>(mediator_, from, to));
}

void StationFacade::repairModule(int index) {
    executeCommand(
        std::make_unique<RepairModuleCommand>(mediator_, index)
    );
}

void StationFacade::damageModule(int index) {
    executeCommand(
        std::make_unique<DamageModuleCommand>(mediator_, index)
    );
}

void StationFacade::distributeEnergy(int index, int percent) {
    executeCommand(std::make_unique<DistributeEnergyCommand>(mediator_, index, percent));
}

void StationFacade::startResearch(int index) {
    executeCommand(
        std::make_unique<StartResearchCommand>(mediator_, index)
    );
}

void StationFacade::buildModule(
    const std::string& type,
    const std::string& name
) {
    executeCommand(
        std::make_unique<BuildModuleCommand>(
            mediator_, type, name
        )
    );
}

void StationFacade::getStatus(int index) {
    executeCommand(
        std::make_unique<StatusCommand>(mediator_, index)
    );
}

void StationFacade::processInput(const std::string& input) {
    if (logger_) logger_->log(LogEvent("INFO", "USER", input));

    if (!handler_->handle(input)) {
        std::cout << "Неизвестная команда. Введите help.\n";
    }
}

bool StationFacade::isRunning() const {
    return running_;
}

void StationFacade::createHandlers() {
    handler_ = createHandlerChain(*this);
}

void StationFacade::stop() {
    running_ = false;
    std::cout << "Завершение работы станции.\n";
}

void StationFacade::saveStation(const std::string& filename) {
    executeCommand(std::make_unique<SaveStationCommand>(mediator_->center(), filename));
}

void StationFacade::loadStation(const std::string& filename) {
    executeCommand(std::make_unique<LoadStationCommand>(mediator_->center(), filename));
}

// числа (сила, время) подобраны на глаз
void StationFacade::triggerEvent(const std::string& type) {
    ActiveEvent event;
    if (type == "solar_storm") event = {type, 12, 5, -1};
    else if (type == "meteor_shower") event = {type, 15, 3, -1};
    else if (type == "cargo_container") event = {type, 1, 4, -1};
    else if (type == "space_anomaly") event = {type, 1, 6, -1};
    else { std::cout << "Неизвестное событие. Используйте solar_storm, meteor_shower, cargo_container или space_anomaly.\n"; return; }
    try { mediator_->center().addActiveEvent(event); std::cout << "Событие добавлено в список активных.\n"; }
    catch (const std::exception& e) { std::cout << "Ошибка события: " << e.what() << "\n"; }
}
