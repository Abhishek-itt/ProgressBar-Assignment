#include "task/SimulatedTask.h"

SimulatedTask::SimulatedTask(std::chrono::milliseconds stepInterval)
    : stepInterval_(stepInterval) {}

bool SimulatedTask::run(ITaskContext& context) {
    for (int percent = 1; percent <= 100; ++percent) {
        if (context.waitForCancel(stepInterval_)) {
            return false;
        }
        context.reportProgress(percent);
    }
    return true;
}
