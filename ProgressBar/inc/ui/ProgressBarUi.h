#pragma once

#include "core/IProgressView.h"
#include "ui/IProgressWindow.h"

#include <atomic>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <thread>

class ProgressBarUi : public IProgressView {
public:
    using WindowFactory = std::function<std::unique_ptr<IProgressWindow>()>;

    explicit ProgressBarUi(WindowFactory createWindow);
    ~ProgressBarUi() override;

    ProgressBarUi(const ProgressBarUi&) = delete;
    ProgressBarUi& operator=(const ProgressBarUi&) = delete;

    bool start(std::function<void()> onCancelRequested) override;
    void updateProgress(int percent) override;
    void closeWindow() override;
    bool isCancelled() const override;
    void join() override;
    void onProgressUpdated(int percent, TaskStatus status) override;

private:
    void uiThreadMain(std::promise<bool> ready);
    void handleUserCancel();

    WindowFactory createWindow_;
    std::function<void()> onCancelRequested_;
    std::atomic<bool> cancelled_{ false };

    std::mutex windowMutex_;
    IProgressWindow* window_ = nullptr;

    std::thread uiThread_;
};
