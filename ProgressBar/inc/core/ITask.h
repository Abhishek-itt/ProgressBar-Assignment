#pragma once

#include "core/ITaskContext.h"

class ITask {
public:
    virtual ~ITask() = default;

    // Runs on a worker thread. Report progress and check for cancellation through context.
    // Return true if the work finished, false if it stopped because of cancellation.
    virtual bool run(ITaskContext& context) = 0;
};
