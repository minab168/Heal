/**
* ============================================================================
 * @file       supervisor
 * @brief      ${DESCRIPTION}
 *
 * Part of the My Project
 *
 * @author     emad
 * @date       2026-11-17
 * ============================================================================
 */


#ifndef APP_INTERFACE_SUPERVISOR_SUPERVISOR_INL_
#define APP_INTERFACE_SUPERVISOR_SUPERVISOR_INL_

#if !defined(APP_INTERFACE_SUPERVISOR_SUPERVISOR_HPP_)
    #error "Do not include this file directly"
#endif


#include "supervisor/supervisor.hpp"
#include "Common/Utils/Check.hpp"
#include "tasks.hpp"


namespace app {

    template<Size NUM_OF_TASKS>
    Void Supervisor<NUM_OF_TASKS>::_initializeTasks() noexcept {

        mut init_delay = 0;
        for (mut i = 0; i < NUM_OF_TASKS; ++i) {
            let& task_info = this->_tasks[i];
            this->_m_runtime[i].ctx.data = task_info.ctx;

            log_info_("Creating task `%s`...", task_info.name);
            mut handle = createTask(
                task_info.entry,
                task_info.name,
                task_info.stack_size,
                &this->_m_runtime[i].ctx,
                static_cast<U32>(task_info.priority),
                task_info.task_stack,
                task_info.tcb
            );
            CHECK_PTR_ELSE_RET_VOID(handle, "Failed to create task `%s`", task_info.name);

            this->_m_runtime[i].handle = handle;
            init_delay += task_info.init_timeout;
        }

        // wait for all task initialized
        delayTask(init_delay);

        log_info_("Checking tasks initialized...");
        for (mut i = 0; i < NUM_OF_TASKS; ++i) {
            if (this->_m_runtime[i].ctx.status.state != TaskState::Ready) {
                log_err_("Task `%s` failed to run", this->_tasks[i].name);
                CHECK_ELSE_LOG_ERR(
                    this->_m_runtime[i].ctx.status.state != TaskState::Faulted,
                    "Error code is `%d`", this->_m_runtime[i].ctx.status.error
                );
                return;
            }
        }
    }


    template <Size NUM_OF_TASKS>
    Void Supervisor<NUM_OF_TASKS>::_checkTasksStatus() noexcept {
        for (mut i = 0; i < NUM_OF_TASKS; ++i) {
            let now_ms = nowMs();
            let& task    = this->_tasks[i];
            mut& runtime = this->_m_runtime[i];
            let& status  = runtime.ctx.status;

            // log_info_("%u, %u, %llu", now_ms, runtime.next_check_ms, task.period_timeout);

            if (runtime.next_check_ms - now_ms < task.period_timeout) continue;

            if (status.counter != runtime.last_beat) {
                runtime.last_beat = status.counter;
                runtime.missed    = 0;
                log_info_("Task '%s' is running correctly", task.name);
            }
            else {
                // corrupted task
            }

            runtime.next_check_ms = now_ms + task.period_timeout;
        }
    }


    template<Size NUM_OF_TASKS>
    Void Supervisor<NUM_OF_TASKS>::_feedWatchdog() noexcept {
        delayTask(100);
        // ...
    }


    template<Size NUM_OF_TASKS>
    Void Supervisor<NUM_OF_TASKS>::takeControl() noexcept {
        log_info_("Initializing tasks...");
        this->_initializeTasks();

        loop {
            this->_checkTasksStatus();
            this->_feedWatchdog();
        }
    }
}


#endif // APP_INTERFACE_SUPERVISOR_SUPERVISOR_INL_
