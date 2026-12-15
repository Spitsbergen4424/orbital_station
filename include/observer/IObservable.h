#pragma once
#include <algorithm>
#include <vector>
#include "observer/IObserver.h"

class IObservable {
public:
    IObservable() = default;
    // подписчиков при копировании не берём, иначе копия будет слать события старому центру
    IObservable(const IObservable&) {}
    IObservable& operator=(const IObservable&) { observers_.clear(); return *this; }
    virtual ~IObservable() = default;
    virtual void subscribe(IObserver* observer) {
        if (observer && std::find(observers_.begin(), observers_.end(), observer) == observers_.end()) observers_.push_back(observer);
    }
    virtual void unsubscribe(IObserver* observer) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
    }
    virtual void notify(const ModuleEvent& event) {
        // копия списка, вдруг кто-то отпишется прямо в callback
        const auto snapshot = observers_;
        for (IObserver* observer : snapshot)
            if (observer && std::find(observers_.begin(), observers_.end(), observer) != observers_.end()) observer->onModuleEvent(event);
    }
private:
    std::vector<IObserver*> observers_;
};
