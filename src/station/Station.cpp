#include "station/Station.h"

#include <algorithm>
#include <stdexcept>
#include <utility>
#include <ostream>

Station::Station(std::size_t maxModules) : modules_(), maxModules_(maxModules) {
    if (maxModules_ == 0) {
        throw std::invalid_argument("Максимальное число модулей должно быть положительным");
    }
}

// копия через clone()
Station::Station(const Station& other) : modules_(), maxModules_(other.maxModules_) {
    modules_.reserve(other.modules_.size());
    for (const std::unique_ptr<Module>& module : other.modules_) {
        modules_.push_back(module->clone());
    }
}

Station& Station::operator=(const Station& other) {
    if (this != &other) {
        // копируем в сторонний вектор, чтобы не сломать this если clone упадёт
        std::vector<std::unique_ptr<Module>> copy;
        copy.reserve(other.modules_.size());
        for (const std::unique_ptr<Module>& module : other.modules_) {
            copy.push_back(module->clone());
        }
        modules_ = std::move(copy);
        maxModules_ = other.maxModules_;
    }
    return *this;
}

// move
Station::Station(Station&& other) noexcept
    : modules_(std::move(other.modules_)), maxModules_(other.maxModules_) {
    other.modules_.clear();
}

Station& Station::operator=(Station&& other) noexcept {
    if (this != &other) {
        modules_ = std::move(other.modules_);
        maxModules_ = other.maxModules_;
        other.modules_.clear();
    }
    return *this;
}

// vector всё сам почистит
Station::~Station() = default;

bool Station::addModule(std::unique_ptr<Module> module) {
    if (!module) {
        return false;  // nullptr
    }
    if (modules_.size() >= maxModules_) {
        return false;  // места нет
    }
    modules_.push_back(std::move(module));
    return true;
}

bool Station::removeById(int id) {
    for (auto it = modules_.begin(); it != modules_.end(); ++it) {
        if ((*it)->getId() == id) {
            modules_.erase(it);
            return true;
        }
    }
    return false;  // не нашли
}

bool Station::removeByIndex(std::size_t index) {
    if (index >= modules_.size()) {
        return false;  // индекс кривой
    }
    modules_.erase(modules_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

Module* Station::findById(int id) {
    for (std::unique_ptr<Module>& module : modules_) {
        if (module->getId() == id) {
            return module.get();
        }
    }
    return nullptr;
}

int Station::indexOf(int id) const {
    for (std::size_t i = 0; i < modules_.size(); ++i) {
        if (modules_[i]->getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool Station::moveModule(std::size_t fromIndex, std::size_t toIndex) {
    if (fromIndex >= modules_.size() || toIndex >= modules_.size()) {
        return false;
    }
    if (fromIndex == toIndex) {
        return true;
    }
    auto first = modules_.begin();
    auto from = static_cast<std::ptrdiff_t>(fromIndex);
    auto to = static_cast<std::ptrdiff_t>(toIndex);
    if (fromIndex < toIndex) {
        std::rotate(first + from, first + from + 1, first + to + 1);
    } else {
        std::rotate(first + to, first + from, first + from + 1);
    }
    return true;
}

void Station::sortByEfficiency() {
    for (StationIterator current = begin(); current != end(); ++current) {
        StationIterator best = current;
        for (StationIterator candidate = current; candidate != end(); ++candidate) {
            if (candidate->getEfficiency() > best->getEfficiency()) {
                best = candidate;
            }
        }
        if (best != current) {
            // swap указателей
            std::iter_swap(current.base(), best.base());
        }
    }
}

std::size_t Station::size() const {
    return modules_.size();
}

std::size_t Station::getMaxModules() const {
    return maxModules_;
}

StationIterator Station::begin() {
    return StationIterator(modules_.begin(), modules_.end());
}

StationIterator Station::end() {
    return StationIterator(modules_.end(), modules_.end());
}

StationIterator Station::getIterator() {
    return begin();
}

ConstStationIterator Station::begin() const {
    return ConstStationIterator(modules_.cbegin(), modules_.cend());
}

ConstStationIterator Station::end() const {
    return ConstStationIterator(modules_.cend(), modules_.cend());
}

ConstStationIterator Station::getIterator() const {
    return begin();
}

std::ostream& operator<<(
    std::ostream& out,
    const Station& station
) {
    out << "Station modules: " << station.size() << "\n";

    int index = 0;

    for (const Module& module : station) {
        out << index++ << ": " << module << "\n";
    }

    return out;
}
