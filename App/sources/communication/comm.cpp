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


#include "communication/comm.hpp"

#include "Common/Utils/Check.Result.hpp"


namespace app::comm {

    Communication::Communication(TaskCtx* ctx) noexcept :
        SupervisedTask(&ctx->status)
    {
        let comm_ctx = static_cast<CommCtx*>(ctx->data);
        this->_port = CommPort(comm_ctx->sender, comm_ctx->receiver);
    }


    void Communication::step() & noexcept {
        let res = this->_port.try_recv();
        CHECK_RES_ELSE_RET_VOID(res, "A new message received from the core");
    }

    bool Communication::init() & noexcept {
        return true;
    }
}

