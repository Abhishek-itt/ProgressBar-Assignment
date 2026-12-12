#include "app/ConsoleHost.h"
#include "task/TaskRunner.h"
#include "task/SimulatedTask.h"
#include "ui/ProgressBarUi.h"
#include "ui/win32/Win32ProgressWindow.h"

#include <memory>

int main() {
    ConsoleHost host(
        [] { return std::make_unique<TaskRunner>(std::make_unique<SimulatedTask>()); },
        [] {
            return std::make_unique<ProgressBarUi>(
                [] { return std::make_unique<Win32ProgressWindow>(); });
        });
    return host.run();
}
