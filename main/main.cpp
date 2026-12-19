#include "Common/Base/Interface/Lang.hpp"
#include "Common/Types/Primitives/Inc.hpp"
#include "supervisor/supervisor.hpp"
#include "tasks.hpp"
#include "Common/Utils/Assert.hpp"


static CommChannel<32> core_comm_ch = {};
static CommChannel<32> comm_core_ch = {};

static CoreCtx core_ctx = {.sender = core_comm_ch.getSender(), .receiver = comm_core_ch.getReceiver()};
static CommCtx comm_ctx = {.sender = comm_core_ch.getSender(), .receiver = core_comm_ch.getReceiver()};


constexpr TaskInfo task_table[NUMBER_OF_TASKS] = {
    {
        .name           = Core::name(),
        .id             = static_cast<U8>(TaskIds::Core),
        .stack_size     = Core::stack_size(),
        .priority       = TaskPriority::Lowest,
        .init_timeout   = 1000,
        .period_timeout = 1000,
        .task_stack     = Core::stack,
        .tcb            = &Core::tcb,
        .entry          = Core::entry,
        .ctx            = &core_ctx
    },
    {
        .name           = Communication::name(),
        .id             = static_cast<U8>(TaskIds::Communication),
        .stack_size     = Communication::stack_size(),
        .priority       = TaskPriority::High,
        .init_timeout   = 1000,
        .period_timeout = 1000,
        .task_stack     = Communication::stack,
        .tcb            = &Communication::tcb,
        .entry          = Communication::entry,
        .ctx            = &comm_ctx
    }
};




// ========= SAFETY FIRST =========================================================================

constexpr size_t taskIdx(TaskIds id) { return static_cast<Size>(id); }

constexpr bool idsMatch() {
    for (size_t i = 0; i < NUMBER_OF_TASKS; ++i)
        if (task_table[i].id != i) return false;
    return true;
}

// static checks to ensure correct TaskId
SURE_STATIC_ASSERT(sizeof(task_table) / sizeof(task_table[0]) == NUMBER_OF_TASKS, "table must follow TaskId");

// static checks to all ids matches
SURE_STATIC_ASSERT(idsMatch(), "table order must follow TaskId");


extern "C"
Void app_main() {

    mut comm_channel = CommChannel<32>();

    // task_table[TaskIds::Core].ctx = CoreCtx{comm_channel.getSender(), comm_channel.getReceiver()};

    mut supervisor = app::Supervisor(task_table);

    supervisor.takeControl();
}
