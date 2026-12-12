#pragma once

#include "core/TaskMonitor.h"
#include "core/TaskStatus.h"

class ITaskRunner {
public:
    virtual ~ITaskRunner() = default;

    virtual bool start() = 0;
    virtual bool requestCancel() = 0;
    virtual void wait() = 0;
    virtual TaskStatus getStatus() const = 0;
    virtual TaskMonitor& monitor() = 0;
};
