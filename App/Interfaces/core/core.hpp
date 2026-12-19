/**
 * ============================================================================
 * @file       Core
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-11-17
 * ============================================================================
 */


#ifndef APP_INTERFACE_CORE_CORE_HPP_
#define APP_INTERFACE_CORE_CORE_HPP_


#include "system.hpp"
#include "status.hpp"
#include "communication/port.hpp"
#include "shared/task.hpp"


namespace app::core {

    using namespace sys;
    using namespace comm;
    using namespace task;


    struct CoreCtx {
        CommChannelSender   sender;
        CommChannelReceiver receiver;
    };


    class Core: public SupervisedTask<Core, 2048, "core"> {
        CommPort _comm = {};

      public:
        explicit Core(TaskCtx* ctx) noexcept;

        Status step() & noexcept;

        Status init() & noexcept;
    };
}

#endif // APP_INTERFACE_CORE_CORE_HPP_
