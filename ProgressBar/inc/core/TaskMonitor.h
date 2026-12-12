#pragma once

#include "core/ITaskObserver.h"
#include "core/TaskStatus.h"

#include <mutex>
#include <vector>

class TaskMonitor {
public:
    void subscribe(ITaskObserver* observer);
    void unsubscribe(ITaskObserver* observer);
    // Observers are called on the calling thread.
    void notifyProgress(int percent, TaskStatus status);

private:
    std::mutex mutex_;
    std::vector<ITaskObserver*> observers_;
};
