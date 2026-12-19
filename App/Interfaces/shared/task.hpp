/**
 * ============================================================================
 * @file       task
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-11-22
 * ============================================================================
 */


#ifndef APP_SHARED_TASK_HPP_
#define APP_SHARED_TASK_HPP_


#include "fixed_string.hpp"
#include "health.hpp"
#include "status.hpp"
#include "system.hpp"
#include "Common/Traits/Base.hpp"
#include "Common/Utils/Check.hpp"


namespace app::task {

    using namespace sys;


    enum class TaskPriority: U8 {
        Lowest = 0,
        VeryLow,
        Low,
        Normal,
        High,
        VeryHigh,
        Highest,
    };


    enum class TaskState: U8 {
        Uninitialized = 0,
        Ready,
        Running,
        Faulted,

        Max
    };


    struct TaskInfo {
        const Char*             name;
        U8                      id;
        Size                    stack_size;
        TaskPriority            priority;
        Size                    init_timeout;
        Size                    period_timeout;
        TaskStackType*          task_stack;
        StaticTask*             tcb;
        TaskFunction            entry;
        Void*                   ctx;
    };


    struct TaskStatus {
        U8        counter: 5;
        TaskState state:   3;
        U8        error:   8;
    };
    SURE_STATIC_ASSERT__NO_MSG(static_cast<U8>(TaskState::Max) < 7);


    struct TaskCtx {
        TaskStatus status;
        Void*      data;
    };


    struct TaskRuntime {
        TaskHandle handle;
        U8         last_beat;
        U8         missed;
        U32        next_check_ms;
        TaskCtx    ctx;
    };


    template<typename D>
    concept TaskLogic = requires(D& d) {
        { d.init() } -> SameAs<Status>;
        requires noexcept(d.init());
        { d.step() } -> SameAs<Status>;
        requires noexcept(d.step());
    };


    template<typename DerivedT, Size STACK_SIZE, FixedString NAME>
    class SupervisedTask {
      protected:
        HealthReporter m_health{};

        explicit SupervisedTask(TaskStatus* status) /* : m_health(ctx) */ {}

      public:
        inline static TaskStackType stack[STACK_SIZE];
        inline static StaticTask    tcb;

        ~SupervisedTask() = default;

        static constexpr Size stack_size() noexcept { return STACK_SIZE; }

        static constexpr const Char* name() noexcept { return NAME; }

        [[noreturn]]
        static Void entry(Void*) noexcept;

        [[noreturn]]
        Void run() noexcept;
    };
}

#include "../../sources/shared/task.inl"

#endif // APP_SHARED_TASK_HPP_
