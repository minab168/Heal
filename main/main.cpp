#include "Common/Base/Interface/Lang.hpp"
#include "Common/Types/Primitives/Inc.hpp"
#include "communication/channel.hpp"
#include "communication/comm.hpp"
#include "core/core.hpp"
#include "supervisor/supervisor.hpp"


using namespace app;

enum class TaskIds: U8 {
    Core,
    Communication,
    // Sensors,

    Count
};

constexpr Size NUMBER_OF_TASKS = static_cast<Size>(TaskIds::Count);


static comm::CommChannel<32> core_comm_ch = {};
static comm::CommChannel<32> comm_core_ch = {};

static core::CoreCtx core_ctx = {.sender = core_comm_ch.getSender(), .receiver = comm_core_ch.getReceiver()};
static comm::CommCtx comm_ctx = {.sender = comm_core_ch.getSender(), .receiver = core_comm_ch.getReceiver()};


constexpr TaskInfo task_table[NUMBER_OF_TASKS] = {
    {
        .name           = core::Core::name(),
        .id             = static_cast<U8>(TaskIds::Core),
        .stack_size     = core::Core::stack_size(),
        .priority       = TaskPriority::Lowest,
        .init_timeout   = 1000,
        .period_timeout = 1000,
        .task_stack     = core::Core::stack,
        .tcb            = &core::Core::tcb,
        .entry          = core::Core::entry,
        .ctx            = &core_ctx
    },
    {
        .name           = comm::Communication::name(),
        .id             = static_cast<U8>(TaskIds::Communication),
        .stack_size     = comm::Communication::stack_size(),
        .priority       = TaskPriority::High,
        .init_timeout   = 1000,
        .period_timeout = 1000,
        .task_stack     = comm::Communication::stack,
        .tcb            = &comm::Communication::tcb,
        .entry          = comm::Communication::entry,
        .ctx            = &comm_ctx
    }
};


static constexpr bool idsMatch() {
    for (size_t i = 0; i < NUMBER_OF_TASKS; ++i)
        if (task_table[i].id != i) return false;
    return true;
}

// static checks to ensure correct TaskId
SURE_STATIC_ASSERT(sizeof(task_table) / sizeof(task_table[0]) == NUMBER_OF_TASKS, "Table must follow TaskId");

// static checks to all ids matches
SURE_STATIC_ASSERT(idsMatch(), "Table order must follow TaskId");




extern "C"
Void app_main() {
    mut supervisor = app::Supervisor(task_table);
    supervisor.takeControl();
}
