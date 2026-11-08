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


#ifndef APP_COMMUNICATION_INTERFACE_INTERFACE_HPP_
#define APP_COMMUNICATION_INTERFACE_INTERFACE_HPP_

#include "system.hpp"
#include "./channel.hpp"

namespace app::comm {

    using namespace sys;


    class CommPort {
        CommChannelSender   sender;
        CommChannelReceiver receiver;

      public:
        constexpr CommPort() noexcept = default;

        CommPort(CommChannelSender s, CommChannelReceiver r) noexcept : sender(s), receiver(r) {}

        Status try_send(const CommFrame& f) noexcept;

        Result<CommFrame, Error> try_recv() noexcept;
    };
}

#endif // APP_COMMUNICATION_INTERFACE_INTERFACE_HPP_
