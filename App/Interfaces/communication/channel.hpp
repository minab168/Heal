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


#ifndef APP_COMMUNICATION_CHANNEL_HPP_
#define APP_COMMUNICATION_CHANNEL_HPP_

#include "Common/Types/Result.hpp"
#include "Common/Ownership/Inc.hpp"
#include "system.hpp"
#include "status.hpp"


namespace app::comm {

    class CommChannelSender;
    class CommChannelReceiver;


    struct CommFrame: NoDefaultCopy {
        U32         id{};
        const Char* data{};
    };


    template<Size MAX_SIZE>
    class CommChannel: NoDefaultCopy {
        QueueHandle_t q_handle = nullptr;
        alignas(CommFrame) U8 q_buffer[MAX_SIZE * sizeof(CommFrame)]{};
        StaticQueue_t q_info{};

      public:
        constexpr CommChannel() noexcept;

        NODISCARD_
        CommChannelSender getSender() const noexcept;

        NODISCARD_
        CommChannelReceiver getReceiver() const noexcept;
    };


    class CommChannelSender {
        QueueHandle_t q_handle = nullptr;

      public:
        constexpr CommChannelSender() noexcept = default;

        explicit CommChannelSender(QueueHandle_t h) noexcept: q_handle(h) {};

        Status send(const CommFrame& frame, U32 timeout_in_tick) noexcept;
    };


    class CommChannelReceiver {
        QueueHandle_t q_handle = nullptr;

    public:
        constexpr CommChannelReceiver() noexcept = default;

        explicit CommChannelReceiver(QueueHandle_t h) noexcept: q_handle(h) {};

        Status recv(U32 timeout_in_tick) noexcept;
    };

}

#include "../../sources/communication/channel.inl"

#endif // APP_COMMUNICATION_CHANNEL_HPP_
