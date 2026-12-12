#pragma once

#include <windows.h>

class ProgressControls {
public:
    static constexpr int kCancelButtonId = 103;

    ProgressControls() = default;
    ~ProgressControls();

    ProgressControls(const ProgressControls&) = delete;
    ProgressControls& operator=(const ProgressControls&) = delete;

    void create(HWND parent, HINSTANCE instance);
    void setPercent(int percent);

private:
    HWND label_ = nullptr;
    HWND bar_ = nullptr;
    HFONT font_ = nullptr;
};
