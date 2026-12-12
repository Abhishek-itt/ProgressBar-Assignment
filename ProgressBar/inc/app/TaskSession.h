#pragma once

#include "app/SessionCoordinator.h"
#include "core/ITaskRunner.h"
#include "core/IProgressView.h"
#include "core/ObserverSubscription.h"

#include <memory>

class TaskSession {
public:
    TaskSession(std::unique_ptr<IProgressView> view, std::unique_ptr<ITaskRunner> runner);

    void run();

private:
    // Order matters: members are destroyed in reverse. The job stops its thread first,
    // then the view stops its thread, and only then does the coordinator go away.
    SessionCoordinator coordinator_;
    std::unique_ptr<IProgressView> view_;
    std::unique_ptr<ITaskRunner> runner_;
    ObserverSubscription viewSubscription_;
    ObserverSubscription coordinatorSubscription_;
};
