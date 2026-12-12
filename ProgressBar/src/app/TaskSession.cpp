#include "app/TaskSession.h"

#include <iostream>
#include <utility>

TaskSession::TaskSession(std::unique_ptr<IProgressView> view, std::unique_ptr<ITaskRunner> runner)
    : view_(std::move(view)),
      runner_(std::move(runner)),
      viewSubscription_(runner_->monitor(), *view_),
      coordinatorSubscription_(runner_->monitor(), coordinator_) {}

void TaskSession::run() {
    if (!view_->start([this] { coordinator_.onCancelRequested(); })) {
        std::cerr << "Failed to create progress window.\n";
        return;
    }

    std::cout << "Process started. Cancel it from the progress window if needed.\n";

    if (!runner_->start()) {
        view_->closeWindow();
        view_->join();
        std::cerr << "Failed to start process.\n";
        return;
    }

    coordinator_.coordinate(*runner_, *view_);

    runner_->wait();
    view_->closeWindow();
    view_->join();

    const bool wasCancelled = runner_->getStatus() == TaskStatus::Cancelled;
    std::cout << (wasCancelled ? "Process cancelled.\n" : "Process completed.\n");
}
