#include "app/ConsoleHost.h"

#include "app/ConsoleMenu.h"
#include "app/TaskSession.h"

#include <iostream>
#include <utility>

ConsoleHost::ConsoleHost(RunnerFactory createRunner, ViewFactory createView)
    : createRunner_(std::move(createRunner)), createView_(std::move(createView)) {}

int ConsoleHost::run() {
    std::cout << "Console host with a GUI progress bar.\n";

    while (true) {
        switch (promptMenuChoice()) {
        case MenuChoice::StartProcess: {
            TaskSession session(createView_(), createRunner_());
            session.run();
            break;
        }
        case MenuChoice::Exit:
            std::cout << "Exiting.\n";
            return 0;
        default:
            std::cout << "Invalid input.\n";
            break;
        }
    }
}
