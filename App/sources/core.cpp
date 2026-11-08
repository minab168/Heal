/**
 * ============================================================================
 * @file       core
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-12-14
 * ============================================================================
 */


#include "core/core.hpp"


namespace app::core {

    Core::Core(TaskCtx* ctx) noexcept :
        SupervisedTask(&ctx->status)
    {
        let core_ctx = static_cast<CoreCtx*>(ctx->data);
        this->_comm = CommPort(core_ctx->sender, core_ctx->receiver);
    }


    void Core::step() & noexcept {
        this->_comm.try_send(CommFrame());
    }

    bool Core::init() & noexcept {
        return true;
    }
}
