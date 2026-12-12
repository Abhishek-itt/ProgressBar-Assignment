#pragma once

#include "core/ITaskRunner.h"
#include "core/ITaskObserver.h"
#include "core/IProgressView.h"

#include <condition_variable>
#include <mutex>

class SessionCoordinator : public ITaskObserver {
public:
    void onCancelRequested();
    void onProgressUpdated(int percent, TaskStatus status) override;
    void coordinate(ITaskRunner& runner, const IProgressView& view);

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    bool finished_ = false;
};
