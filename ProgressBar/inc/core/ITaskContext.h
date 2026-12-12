#pragma once

#include <chrono>

// What a running task can use. Call these from the thread that runs the task.
class ITaskContext {
public:
    virtual ~ITaskContext() = default;

    virtual void reportProgress(int percent) = 0;
    virtual bool isCancelRequested() const = 0;
    // Sleeps for up to the duration. Returns true at once if cancellation is requested.
    virtual bool waitForCancel(std::chrono::milliseconds duration) = 0;
};
