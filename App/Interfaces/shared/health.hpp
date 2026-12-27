/**
 * ============================================================================
 * @file       health
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-12-14
 * ============================================================================
 */


#ifndef APP_INTERFACES_SHARED_HEALTH_HPP_
#define APP_INTERFACES_SHARED_HEALTH_HPP_

#include "Common/Utils/Logging/Log.hpp"

namespace app {


    class HealthReporter {
      public:
        Void starting() noexcept {
            log_err_("HealthReporter::starting() is not implemented yet.");
        };

        Void ready() noexcept {
            log_err_("HealthReporter::ready() is not implemented yet.");
        };

        Void beat() noexcept {
            log_err_("HealthReporter::beat() is not implemented yet.");
        };

        Void fault() noexcept {
            log_err_("HealthReporter::fault() is not implemented yet.");
        };

    };
}

#endif // APP_INTERFACES_SHARED_HEALTH_HPP_
