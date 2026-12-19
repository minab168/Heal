/**
 * ============================================================================
 * @file       task
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-12-16
 * ============================================================================
 */


#ifndef APP_SHARED_TASK_INL_
#define APP_SHARED_TASK_INL_

#if !defined(APP_SHARED_TASK_HPP_)
    #error "Do not include this file directly"
#endif


namespace app::task {

    template <typename DerivedT, Size STACK_SIZE, FixedString NAME>
    Void SupervisedTask<DerivedT, STACK_SIZE, NAME>::entry(Void* args) noexcept {
        SURE_STATIC_ASSERT(TaskLogic<DerivedT>, "Task logic must provide `bool init()` and `void step()`.");

        mut ctx = static_cast<TaskCtx*>(args);
        mut obj = DerivedT(ctx);
        obj.run();
    }


    template<typename DerivedT, Size STACK_SIZE, FixedString NAME>
    Void SupervisedTask<DerivedT, STACK_SIZE, NAME>::run() noexcept {
        mut& self = static_cast<DerivedT&>(*this);

        // this->m_health.starting();
        if (self.init().is_err()) {
            // m_health.fault();
            loop { delayTask(MAX_DELAY_MS); }
        }

        // this->m_health.ready();
        loop {
            self.step();
            // this->m_health.beat();
        }
    }
}


#endif // APP_SHARED_TASK_INL_
