# Progress Bar

A console application that runs a task in the background and shows its progress in a separate window with a Cancel button.

## Build

Requirements: Windows 10 or 11, and Visual Studio 2026 with the **Desktop development with C++** workload (toolset v145).

1. Open `ProgressBar.slnx`.
2. Select **Release** and **x64**.
3. Build the solution.

The executable is written to `x64\Release\ProgressBar.exe`.

## Dependencies

No third-party libraries. The code uses the C++20 standard library and the Windows SDK. The C++ runtime is linked statically, so no redistributable package is needed.

## GUI framework

Plain Win32 with the Windows Common Controls progress bar. No GUI framework.

## Run

Start `ProgressBar.exe`, type `1` to start a process or `2` to exit. Use **Cancel** or the window's close button to stop a running process.
