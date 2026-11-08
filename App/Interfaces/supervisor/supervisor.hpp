/**
 * ============================================================================
 * @file       Supervisor
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-11-17
 * ============================================================================
 */


#ifndef APP_INTERFACE_SUPERVISOR_SUPERVISOR_HPP_
#define APP_INTERFACE_SUPERVISOR_SUPERVISOR_HPP_

#include "Common/Types/Primitives/Inc.hpp"
#include "system.hpp"
#include "shared/task.hpp"


namespace app {

    using namespace sys;
    using namespace task;


    template<Size NUM_OF_TASKS>
    class Supervisor {
        const TaskInfo (&_tasks)[NUM_OF_TASKS] = {}; // TODO: Change it to sure::Array
        TaskRuntime    _m_runtime[NUM_OF_TASKS] = {};

        Void _initializeTasks() noexcept;

        Void _checkTasksStatus() noexcept;

        Void _feedWatchdog() noexcept;

    public:
        constexpr Supervisor() = default;

        explicit Supervisor(const TaskInfo (&tasks)[NUM_OF_TASKS]) noexcept : _tasks(tasks) {}

        [[noreturn]]
        Void takeControl() noexcept;
    };
}

#include "../../sources/supervisor/supervisor.inl"

#endif // APP_INTERFACE_SUPERVISOR_SUPERVISOR_HPP_
