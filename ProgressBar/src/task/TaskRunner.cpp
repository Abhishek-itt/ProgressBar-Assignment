#include "task/TaskRunner.h"

#include <utility>

TaskRunner::TaskRunner(std::unique_ptr<ITask> task)
    : task_(std::move(task)) {}

TaskRunner::~TaskRunner() {
    requestCancel();
    wait();
}

bool TaskRunner::start() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (status_ != TaskStatus::Idle) {
        return false;
    }

    // Set the status after creating the thread, so a failed creation leaves the job Idle.
    worker_ = std::thread(&TaskRunner::run, this);
    status_ = TaskStatus::Running;
    return true;
}

bool TaskRunner::requestCancel() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (status_ != TaskStatus::Running || cancelRequested_) {
        return false;
    }

    cancelRequested_ = true;
    cancelCv_.notify_all();
    return true;
}

void TaskRunner::wait() {
    if (worker_.joinable()) {
        worker_.join();
    }
}

TaskStatus TaskRunner::getStatus() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return status_;
}

TaskMonitor& TaskRunner::monitor() {
    return monitor_;
}

void TaskRunner::reportProgress(int percent) {
    percent_ = percent;
    monitor_.notifyProgress(percent, TaskStatus::Running);
}

bool TaskRunner::isCancelRequested() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return cancelRequested_;
}

bool TaskRunner::waitForCancel(std::chrono::milliseconds duration) {
    std::unique_lock<std::mutex> lock(mutex_);
    return cancelCv_.wait_for(lock, duration, [this] { return cancelRequested_; });
}

void TaskRunner::run() {
    reportProgress(0);
    const bool finished = task_->run(*this);
    if (finished) {
        percent_ = 100;
    }

    const TaskStatus finalStatus = finished ? TaskStatus::Completed : TaskStatus::Cancelled;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        status_ = finalStatus;
    }

    monitor_.notifyProgress(percent_, finalStatus);
}
