#pragma once

#include <iterator>
#include <memory>
#include <vector>

#include "modules/Module.h"

using ModuleContainer = std::vector<std::unique_ptr<Module>>;

// итератор по модулям, отдаёт Module& а не unique_ptr
class StationIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = Module;
    using difference_type = std::ptrdiff_t;
    using pointer = Module*;
    using reference = Module&;

    StationIterator() = default;
    StationIterator(ModuleContainer::iterator current, ModuleContainer::iterator end);

    Module& operator*() const;
    StationIterator& operator++();

    Module* operator->() const { return current_->get(); }
    bool operator==(const StationIterator& other) const;
    bool operator!=(const StationIterator& other) const;

    bool hasNext() const;

    ModuleContainer::iterator base() const;

private:
    ModuleContainer::iterator current_;
    ModuleContainer::iterator end_;
};

// const-версия
class ConstStationIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = Module;
    using difference_type = std::ptrdiff_t;
    using pointer = const Module*;
    using reference = const Module&;

    ConstStationIterator() = default;
    ConstStationIterator(ModuleContainer::const_iterator current, ModuleContainer::const_iterator end);

    const Module& operator*() const;
    ConstStationIterator& operator++();

    const Module* operator->() const { return current_->get(); }
    bool operator==(const ConstStationIterator& other) const;
    bool operator!=(const ConstStationIterator& other) const;

    bool hasNext() const;

private:
    ModuleContainer::const_iterator current_;
    ModuleContainer::const_iterator end_;
};
