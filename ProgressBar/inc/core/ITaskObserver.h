#pragma once

#include "core/TaskStatus.h"

class ITaskObserver {
public:
    virtual ~ITaskObserver() = default;

    virtual void onProgressUpdated(int percent, TaskStatus status) = 0;
};
