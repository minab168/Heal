/**
 * ============================================================================
 * @file       Error
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-11-17
 * ============================================================================
 */


#ifndef COMMON_ERROR_HPP
#define COMMON_ERROR_HPP


struct Unit {};


enum class Error: U8 {
    None    = 0,
    Unknown = 1,

    NotImplemented,

    SendingFailure,
    ReceivingFailure,
    // ...
};


template<typename T>
using EResult = Result<T, Error>;


using Status = Result<Unit, Error>;


#define NO_ERROR          Error::None
#define STATUS_OK         Status::ok({})
#define STATUS_FAIL(err_) Status::err(err_)


#define CHECK_ELSE_RET_STATUS_OK(cond_, msg_, ...)          CHECK_ELSE_RET(cond_, STATUS_OK, msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_OK__LOG_WRN(cond_, msg_, ...) CHECK_ELSE_RET__LOG_WRN(cond_, STATUS_OK, msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_OK__NO_LOG(cond_)             CHECK_ELSE_RET__NO_LOG(cond_, STATUS_OK)

#define CHECK_ELSE_RET_STATUS_FAIL(cond_, err_, msg_, ...)          CHECK_ELSE_RET(cond_, STATUS_FAIL(err_), msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_FAIL__LOG_WRN(cond_, err_, msg_, ...) CHECK_ELSE_RET__LOG_WRN(cond_, STATUS_FAIL(err_), msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_FAIL__NO_LOG(cond_, err_)             CHECK_ELSE_RET__NO_LOG(cond_, STATUS_FAIL(err_))

#endif // COMMON_ERROR_HPP
