#include "core/TaskMonitor.h"

#include <algorithm>

void TaskMonitor::subscribe(ITaskObserver* observer) {
    if (!observer) {
        return;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    if (std::find(observers_.begin(), observers_.end(), observer) == observers_.end()) {
        observers_.push_back(observer);
    }
}

void TaskMonitor::unsubscribe(ITaskObserver* observer) {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.erase(
        std::remove(observers_.begin(), observers_.end(), observer),
        observers_.end()
    );
}

void TaskMonitor::notifyProgress(int percent, TaskStatus status) {
    const int clampedPercent = std::clamp(percent, 0, 100);
    std::vector<ITaskObserver*> snapshot;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        snapshot = observers_;
    }

    // Notify outside the lock so an observer can call back in without deadlocking.
    for (ITaskObserver* observer : snapshot) {
        observer->onProgressUpdated(clampedPercent, status);
    }
}
