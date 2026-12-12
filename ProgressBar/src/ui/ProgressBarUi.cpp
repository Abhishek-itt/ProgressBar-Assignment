#include "ui/ProgressBarUi.h"

#include <utility>

ProgressBarUi::ProgressBarUi(WindowFactory createWindow)
    : createWindow_(std::move(createWindow)) {}

ProgressBarUi::~ProgressBarUi() {
    closeWindow();
    join();
}

bool ProgressBarUi::start(std::function<void()> onCancelRequested) {
    if (uiThread_.joinable()) {
        return false;
    }

    cancelled_.store(false);
    onCancelRequested_ = std::move(onCancelRequested);

    std::promise<bool> ready;
    std::future<bool> readyFuture = ready.get_future();
    uiThread_ = std::thread(&ProgressBarUi::uiThreadMain, this, std::move(ready));
    return readyFuture.get();
}

void ProgressBarUi::updateProgress(int percent) {
    std::lock_guard<std::mutex> lock(windowMutex_);
    if (window_) {
        window_->postProgress(percent);
    }
}

void ProgressBarUi::closeWindow() {
    std::lock_guard<std::mutex> lock(windowMutex_);
    if (window_) {
        window_->postClose();
    }
}

bool ProgressBarUi::isCancelled() const {
    return cancelled_.load();
}

void ProgressBarUi::join() {
    if (uiThread_.joinable()) {
        uiThread_.join();
    }
}

void ProgressBarUi::onProgressUpdated(int percent, TaskStatus) {
    updateProgress(percent);
}

void ProgressBarUi::handleUserCancel() {
    if (!cancelled_.exchange(true) && onCancelRequested_) {
        onCancelRequested_();
    }
}

void ProgressBarUi::uiThreadMain(std::promise<bool> ready) {
    const std::unique_ptr<IProgressWindow> window = createWindow_();

    if (!window || !window->create([this] { handleUserCancel(); })) {
        ready.set_value(false);
        return;
    }

    {
        std::lock_guard<std::mutex> lock(windowMutex_);
        window_ = window.get();
    }

    ready.set_value(true);
    window->run();

    // Clear the pointer before the window object is destroyed.
    std::lock_guard<std::mutex> lock(windowMutex_);
    window_ = nullptr;
}
