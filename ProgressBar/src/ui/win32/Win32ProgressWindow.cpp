#include "ui/win32/Win32ProgressWindow.h"

#include <utility>

namespace {

constexpr UINT kMsgSetProgress = WM_APP + 1;
constexpr UINT kMsgCloseWindow = WM_APP + 2;
constexpr int kClientWidth = 400;
constexpr int kClientHeight = 122;
constexpr wchar_t kWindowClassName[] = L"ConsoleOwnedProgressWindow";

HWND findConsoleOwnerWindow() {
    HWND console = GetConsoleWindow();
    if (!console) {
        return nullptr;
    }
    // In Windows Terminal the console window is a hidden stand-in; its root owner is the visible one.
    HWND rootOwner = GetAncestor(console, GA_ROOTOWNER);
    return rootOwner ? rootOwner : console;
}

}

bool Win32ProgressWindow::create(std::function<void()> onUserCancel) {
    onUserCancel_ = std::move(onUserCancel);

    const HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = &Win32ProgressWindow::windowProc;
    wc.hInstance = instance;
    wc.lpszClassName = kWindowClassName;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    RegisterClassW(&wc);

    RECT desired{ 0, 0, kClientWidth, kClientHeight };
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
    AdjustWindowRectEx(&desired, style, FALSE, 0);

    // For a top-level window, the parent argument sets the owner. Windows then keeps this
    // window above the owner, and hides and restores it when the owner is minimised.
    hwnd_ = CreateWindowExW(
        0,
        kWindowClassName,
        L"Progress",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        desired.right - desired.left,
        desired.bottom - desired.top,
        findConsoleOwnerWindow(),
        nullptr,
        instance,
        this
    );

    if (!hwnd_) {
        return false;
    }

    ShowWindow(hwnd_, SW_SHOW);
    return true;
}

void Win32ProgressWindow::run() {
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
}

void Win32ProgressWindow::postProgress(int percent) {
    post(kMsgSetProgress, static_cast<WPARAM>(percent));
}

void Win32ProgressWindow::postClose() {
    post(kMsgCloseWindow, 0);
}

void Win32ProgressWindow::post(UINT message, WPARAM wParam) {
    std::lock_guard<std::mutex> lock(hwndMutex_);
    if (hwnd_) {
        PostMessageW(hwnd_, message, wParam, 0);
    }
}

LRESULT CALLBACK Win32ProgressWindow::windowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_CREATE) {
        auto* createStruct = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(createStruct->lpCreateParams));
    }

    auto* self = reinterpret_cast<Win32ProgressWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    return self ? self->handleMessage(hwnd, uMsg, wParam, lParam)
                : DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

LRESULT Win32ProgressWindow::handleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        controls_.create(hwnd, reinterpret_cast<CREATESTRUCTW*>(lParam)->hInstance);
        return 0;

    case kMsgSetProgress:
        controls_.setPercent(static_cast<int>(wParam));
        return 0;

    case kMsgCloseWindow:
        DestroyWindow(hwnd);
        return 0;

    case WM_COMMAND:
        if (LOWORD(wParam) == ProgressControls::kCancelButtonId && HIWORD(wParam) == BN_CLICKED) {
            SendMessageW(hwnd, WM_CLOSE, 0, 0);
            return 0;
        }
        break;

    case WM_CLOSE:
        onUserCancel_();
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        {
            std::lock_guard<std::mutex> lock(hwndMutex_);
            hwnd_ = nullptr;
        }
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}
