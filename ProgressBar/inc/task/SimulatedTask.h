#pragma once

#include "core/ITask.h"

#include <chrono>

class SimulatedTask : public ITask {
public:
    explicit SimulatedTask(std::chrono::milliseconds stepInterval = std::chrono::milliseconds(50));

    bool run(ITaskContext& context) override;

private:
    const std::chrono::milliseconds stepInterval_;
};
