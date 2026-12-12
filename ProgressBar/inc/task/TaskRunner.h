#pragma once

#include "core/ITaskRunner.h"
#include "core/ITask.h"

#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>

class TaskRunner : public ITaskRunner, private ITaskContext {
public:
    explicit TaskRunner(std::unique_ptr<ITask> task);
    ~TaskRunner() override;

    TaskRunner(const TaskRunner&) = delete;
    TaskRunner& operator=(const TaskRunner&) = delete;

    bool start() override;
    bool requestCancel() override;
    void wait() override;
    TaskStatus getStatus() const override;
    TaskMonitor& monitor() override;

private:
    void reportProgress(int percent) override;
    bool isCancelRequested() const override;
    bool waitForCancel(std::chrono::milliseconds duration) override;

    void run();

    const std::unique_ptr<ITask> task_;
    TaskMonitor monitor_;

    mutable std::mutex mutex_;
    std::condition_variable cancelCv_;
    bool cancelRequested_ = false;
    TaskStatus status_ = TaskStatus::Idle;
    // Used only by the worker thread.
    int percent_ = 0;

    std::thread worker_;
};
