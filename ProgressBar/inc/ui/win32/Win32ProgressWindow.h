#pragma once

#include "ui/IProgressWindow.h"
#include "ui/win32/ProgressControls.h"

#include <windows.h>

#include <functional>
#include <mutex>

class Win32ProgressWindow : public IProgressWindow {
public:
    Win32ProgressWindow() = default;

    Win32ProgressWindow(const Win32ProgressWindow&) = delete;
    Win32ProgressWindow& operator=(const Win32ProgressWindow&) = delete;

    bool create(std::function<void()> onUserCancel) override;
    void run() override;
    void postProgress(int percent) override;
    void postClose() override;

private:
    static LRESULT CALLBACK windowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT handleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    void post(UINT message, WPARAM wParam);

    std::function<void()> onUserCancel_;
    std::mutex hwndMutex_;
    HWND hwnd_ = nullptr;
    ProgressControls controls_;
};
