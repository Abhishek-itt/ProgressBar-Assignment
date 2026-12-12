#include "app/ConsoleMenu.h"

#include <iostream>
#include <string>

MenuChoice promptMenuChoice() {
    std::cout << "\nProcess Runner\n"
              << "1. Start Process\n"
              << "2. Exit\n"
              << "Select an option: ";

    std::string choice;
    if (!std::getline(std::cin, choice)) {
        return MenuChoice::Exit;
    }

    if (choice == "1") {
        return MenuChoice::StartProcess;
    }
    if (choice == "2") {
        return MenuChoice::Exit;
    }
    return MenuChoice::Invalid;
}
