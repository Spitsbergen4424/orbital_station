#include "commands/Command.h"

ActivateModuleCommand::ActivateModuleCommand(
    std::shared_ptr<StationMediator> mediator, int index)
    : mediator_(mediator), index_(index) {}

void ActivateModuleCommand::execute() {
    mediator_->activateModule(index_);
}

DeactivateModuleCommand::DeactivateModuleCommand(
    std::shared_ptr<StationMediator> mediator, int index)
    : mediator_(mediator), index_(index) {}

void DeactivateModuleCommand::execute() {
    mediator_->deactivateModule(index_);
}

MoveModuleCommand::MoveModuleCommand(
    std::shared_ptr<StationMediator> mediator, int from, int to)
    : mediator_(mediator), from_(from), to_(to) {}

void MoveModuleCommand::execute() {
    mediator_->moveModule(from_, to_);
}

RepairModuleCommand::RepairModuleCommand(
    std::shared_ptr<StationMediator> mediator, int index)
    : mediator_(mediator), index_(index) {}

void RepairModuleCommand::execute() {
    mediator_->repairModule(index_);
}

DamageModuleCommand::DamageModuleCommand(std::shared_ptr<StationMediator> mediator, int index)
    : mediator_(mediator), index_(index) {}

void DamageModuleCommand::execute() {
    mediator_->damageModule(index_);
}

DistributeEnergyCommand::DistributeEnergyCommand(
    std::shared_ptr<StationMediator> mediator, int index, int percent)
    : mediator_(mediator), index_(index), percent_(percent) {}

void DistributeEnergyCommand::execute() {
    mediator_->distributeEnergy(index_, percent_);
}

StartResearchCommand::StartResearchCommand(
    std::shared_ptr<StationMediator> mediator, int index)
    : mediator_(mediator), index_(index) {}

void StartResearchCommand::execute() {
    mediator_->startResearch(index_);
}

BuildModuleCommand::BuildModuleCommand(std::shared_ptr<StationMediator> mediator, const std::string& type, const std::string& name)
    : mediator_(mediator), type_(type), name_(name) {}

void BuildModuleCommand::execute() {
    mediator_->buildModule(type_, name_);
}

StatusCommand::StatusCommand(
    std::shared_ptr<StationMediator> mediator, int index)
    : mediator_(mediator), index_(index) {}

void StatusCommand::execute() {
    mediator_->getStatus(index_);
}

#include "persistence/StationSaver.h"
#include "persistence/StationLoader.h"
#include "logging/LoggingProxy.h"
#include <iostream>
#include <exception>

SaveStationCommand::SaveStationCommand(CommandCenter& center, std::string filename)
    : center_(center), filename_(std::move(filename)) {}
// TODO: save/load можно было бы тоже через посредника, но пока так
void SaveStationCommand::execute() {
    try { StationSaver().save(center_, filename_); std::cout << "Состояние станции сохранено.\n"; }
    catch (const std::exception& e) { std::cout << "Ошибка сохранения: " << e.what() << "\n"; }
}
LoadStationCommand::LoadStationCommand(CommandCenter& center, std::string filename)
    : center_(center), filename_(std::move(filename)) {}
void LoadStationCommand::execute() {
    try { auto snapshot = StationLoader().load(filename_); center_.restore(snapshot); LoggingProxy::globalLog("LOAD", "Состояние станции загружено из " + filename_); std::cout << "Состояние станции восстановлено.\n"; }
    catch (const std::exception& e) { std::cout << "Ошибка загрузки: " << e.what() << "\n"; }
}
