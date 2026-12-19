/**
 * ============================================================================
 * @file       channel
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-12-15
 * ============================================================================
 */


#ifndef APP_COMMUNICATION_CHANNEL_INL_
#define APP_COMMUNICATION_CHANNEL_INL_

#include "status.hpp"
#include "Common/Utils/Check.hpp"

#if !defined(APP_COMMUNICATION_CHANNEL_HPP_)
    #error "Do not include this file directly"
#endif


namespace app::comm {


    template <Size MAX_SIZE>
    constexpr CommChannel<MAX_SIZE>::CommChannel() noexcept {
        this->q_handle = xQueueCreateStatic(
            MAX_SIZE,
            sizeof(CommFrame),
            this->q_buffer,
            &this->q_info
        );

        // It should never fails
        CHECK_PTR_ELSE_ABORT(this->q_handle, "Failed to allocate static queue");
    }


    template <Size MAX_SIZE>
    CommChannelSender CommChannel<MAX_SIZE>::getSender() const noexcept {
        return CommChannelSender(this->q_handle);
    }


    inline Status CommChannelSender::send(const CommFrame& frame, const U32 timeout_in_tick) noexcept {
        let res = xQueueSend(this->q_handle, &frame, timeout_in_tick);
        CHECK_ELSE_RET_STATUS_FAIL(res == pdTRUE, FailKind::SendingFailure, "Failed to send frame into queue!");
        return STATUS_OK;
    }


    template <Size MAX_SIZE>
    CommChannelReceiver CommChannel<MAX_SIZE>::getReceiver() const noexcept {
        return CommChannelReceiver(this->q_handle);
    }


    inline Status CommChannelReceiver::recv(const U32 timeout_in_tick) noexcept {
        if (!CHECK_IF_VALID_PTR(this->q_handle)) {
            return STATUS_FAIL(FailKind::NotInitialized);
        }

        mut frame = CommFrame();
        xQueueReceive(this->q_handle, &frame, timeout_in_tick);
        return STATUS_OK;
    }
}


#endif // APP_COMMUNICATION_CHANNEL_INL_