#pragma once

#include <functional>

class IProgressWindow {
public:
    virtual ~IProgressWindow() = default;

    // Creates and shows the window. onUserCancel is called on the UI thread.
    virtual bool create(std::function<void()> onUserCancel) = 0;
    virtual void run() = 0;

    // These two are safe to call from any thread, and do nothing after the window has closed.
    virtual void postProgress(int percent) = 0;
    virtual void postClose() = 0;
};
