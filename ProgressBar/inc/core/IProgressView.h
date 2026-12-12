#pragma once

#include "core/ITaskObserver.h"

#include <functional>

class IProgressView : public ITaskObserver {
public:
    // onCancelRequested may run on the view's own thread.
    virtual bool start(std::function<void()> onCancelRequested) = 0;
    // updateProgress and closeWindow are safe to call from any thread.
    virtual void updateProgress(int percent) = 0;
    virtual void closeWindow() = 0;
    virtual bool isCancelled() const = 0;
    virtual void join() = 0;
};
