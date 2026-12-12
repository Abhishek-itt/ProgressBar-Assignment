#pragma once

enum class MenuChoice {
    StartProcess,
    Exit,
    Invalid
};

MenuChoice promptMenuChoice();
