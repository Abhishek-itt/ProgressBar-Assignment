#pragma once

#include "core/ITaskRunner.h"
#include "core/IProgressView.h"

#include <functional>
#include <memory>

class ConsoleHost {
public:
    using RunnerFactory = std::function<std::unique_ptr<ITaskRunner>()>;
    using ViewFactory = std::function<std::unique_ptr<IProgressView>()>;

    ConsoleHost(RunnerFactory createRunner, ViewFactory createView);

    int run();

private:
    RunnerFactory createRunner_;
    ViewFactory createView_;
};
