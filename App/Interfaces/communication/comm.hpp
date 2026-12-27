/**
 * ============================================================================
 * @file       comm
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-12-15
 * ============================================================================
 */


#ifndef APP_COMMUNICATION_COMM_HPP_
#define APP_COMMUNICATION_COMM_HPP_


// #include "status.hpp"
#include "communication/port.hpp"
#include "shared/task.hpp"


namespace app::comm {

    using namespace task;


    struct CommCtx {
        CommChannelSender   sender;
        CommChannelReceiver receiver;
    };


    class Communication: public SupervisedTask<Communication, 2048, "communication"> {
        CommPort _port = {};

      public:
        explicit Communication(TaskCtx* ctx) noexcept;

        Status step() & noexcept;

        Status init() & noexcept;

    };
}

#endif // APP_COMMUNICATION_COMM_HPP_
