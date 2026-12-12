#pragma once

#include "core/ITaskObserver.h"
#include "core/TaskMonitor.h"

class ObserverSubscription {
public:
    ObserverSubscription(TaskMonitor& monitor, ITaskObserver& observer)
        : monitor_(monitor), observer_(observer) {
        monitor_.subscribe(&observer_);
    }

    ~ObserverSubscription() {
        monitor_.unsubscribe(&observer_);
    }

    ObserverSubscription(const ObserverSubscription&) = delete;
    ObserverSubscription& operator=(const ObserverSubscription&) = delete;

private:
    TaskMonitor& monitor_;
    ITaskObserver& observer_;
};
