/**
 * ============================================================================
 * @file       port
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-12-15
 * ============================================================================
 */


#include "status.hpp"
#include "communication/port.hpp"

namespace app::comm {

    Status CommPort::try_send(const CommFrame& frame) noexcept {
        return this->sender.send(frame, 0);
    }


    Status CommPort::try_recv() noexcept {
        return this->receiver.recv(0);
    }
}
