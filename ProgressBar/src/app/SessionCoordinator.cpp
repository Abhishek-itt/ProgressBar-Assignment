#include "app/SessionCoordinator.h"

void SessionCoordinator::onCancelRequested() {
    // Taking the lock means this notification cannot fall between the waiter's
    // check of isCancelled() and the moment it goes to sleep.
    std::lock_guard<std::mutex> lock(mutex_);
    cv_.notify_all();
}

void SessionCoordinator::onProgressUpdated(int, TaskStatus status) {
    if (status == TaskStatus::Completed || status == TaskStatus::Cancelled) {
        std::lock_guard<std::mutex> lock(mutex_);
        finished_ = true;
        cv_.notify_all();
    }
}

void SessionCoordinator::coordinate(ITaskRunner& runner, const IProgressView& view) {
    std::unique_lock<std::mutex> lock(mutex_);
    cv_.wait(lock, [this, &view] { return finished_ || view.isCancelled(); });

    if (!finished_) {
        // Never hold our lock while calling into the job.
        lock.unlock();
        runner.requestCancel();
        lock.lock();
        cv_.wait(lock, [this] { return finished_; });
    }
}
