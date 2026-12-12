#include "ui/win32/ProgressControls.h"

#include <commctrl.h>

#include <algorithm>
#include <string>

#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

namespace {

constexpr int kLabelId = 101;
constexpr int kProgressId = 102;

HFONT createUiFont() {
    NONCLIENTMETRICSW metrics{};
    metrics.cbSize = sizeof(metrics);
    if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0)) {
        return CreateFontIndirectW(&metrics.lfMessageFont);
    }
    return static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
}

HWND createChild(HWND parent, HINSTANCE instance, const wchar_t* className, const wchar_t* text,
                 DWORD style, int id, int x, int y, int width, int height) {
    return CreateWindowExW(
        0, className, text,
        WS_CHILD | WS_VISIBLE | style,
        x, y, width, height,
        parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        instance, nullptr
    );
}

}

ProgressControls::~ProgressControls() {
    if (font_ && font_ != GetStockObject(DEFAULT_GUI_FONT)) {
        DeleteObject(font_);
    }
}

void ProgressControls::create(HWND parent, HINSTANCE instance) {
    INITCOMMONCONTROLSEX icc{ sizeof(icc), ICC_PROGRESS_CLASS };
    InitCommonControlsEx(&icc);

    label_ = createChild(parent, instance, L"STATIC", L"Progress: 0%", 0, kLabelId, 20, 16, 360, 20);
    bar_ = createChild(parent, instance, PROGRESS_CLASSW, nullptr, 0, kProgressId, 20, 42, 360, 22);
    HWND cancelButton = createChild(parent, instance, L"BUTTON", L"Cancel", BS_PUSHBUTTON,
                                    kCancelButtonId, 155, 78, 90, 28);
    SendMessageW(bar_, PBM_SETRANGE, 0, MAKELPARAM(0, 100));

    font_ = createUiFont();
    if (font_) {
        SendMessageW(label_, WM_SETFONT, reinterpret_cast<WPARAM>(font_), TRUE);
        SendMessageW(cancelButton, WM_SETFONT, reinterpret_cast<WPARAM>(font_), TRUE);
    }
}

void ProgressControls::setPercent(int percent) {
    const int clamped = std::clamp(percent, 0, 100);
    SendMessageW(bar_, PBM_SETPOS, static_cast<WPARAM>(clamped), 0);
    const std::wstring text = L"Progress: " + std::to_wstring(clamped) + L"%";
    SetWindowTextW(label_, text.c_str());
}
