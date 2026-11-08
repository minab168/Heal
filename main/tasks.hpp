/**
 * ============================================================================
 * @file       tasks
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-11-22
 * ============================================================================
 */


#ifndef MAIN_TASKS_HPP_
#define MAIN_TASKS_HPP_


#include "Common/Utils/Check.hpp"
#include "core/core.hpp"
#include "communication/comm.hpp"
#include "shared/task.hpp"


using namespace app;
using namespace app::core;
using namespace app::comm;


enum class TaskIds: U8 {
    Core,
    Communication,
    // Sensors,

    Count
};
constexpr Size NUMBER_OF_TASKS = static_cast<Size>(TaskIds::Count);


#endif // MAIN_TASKS_HPP_
