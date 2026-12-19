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


    Status Communication::step() & noexcept {
        let res = this->_port.try_recv();
        if (res.is_err() && do_move(res.error()).value_or_abort().kind() != FailKind::TimedOut) {
            log_err_("A new message received from the core");
            return STATUS_FAIL(FailKind::ReceivingFailure);
        }

        delayTask(100);
        return STATUS_OK;
    }

    
    Status Communication::init() & noexcept {
        return STATUS_OK;
    }
}

