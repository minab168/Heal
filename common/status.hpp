/**
 * ============================================================================
 * @file       status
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

#include "system.hpp"
#include "Common/Types/Result.hpp"


struct Unit {};


enum class FailKind: U8 {
    General = 0,
    Unknown = 1,

    NotImplemented,
    NotInitialized,

    SendingFailure,
    ReceivingFailure,

    TimedOut
    // ...
};


class Error: NoDefaultCopy {
    Size     _code{};
    FailKind _kind = FailKind::Unknown;
    Size     _timestamp{};

  public:
    constexpr Error() noexcept = default;

    Error(const Size c, const FailKind k, const Size t) noexcept: _code(c), _kind(k), _timestamp(t) {}

    NODISCARD_
    Size code() const noexcept { return _code; }

    NODISCARD_
    FailKind kind() const noexcept { return _kind; }

    NODISCARD_
    Size timestamp() const noexcept { return _timestamp; }
};



template<typename T>
using EResult = Result<T, Error>;


using Status = Result<Unit, Error>;


#define NO_ERROR            Error::None
#define STATUS_OK           Status::ok({})
#define STATUS_ERR(err_)    Status::err(err_)
#define ERROR_GENERAL       Error(0, FailKind::General, sys::nowMs())
#define ERROR_KIND(kind_)   Error(0, kind_, sys::nowMs())
#define ERROR(code_, kind_) Error(code_, kind_, sys::nowMs())
#define STATUS_FAIL(kind_)  Status::err(ERROR_KIND(kind_))


#define CHECK_ELSE_RET_STATUS_OK(cond_, msg_, ...)          CHECK_ELSE_RET(cond_, STATUS_OK, msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_OK__LOG_WRN(cond_, msg_, ...) CHECK_ELSE_RET__LOG_WRN(cond_, STATUS_OK, msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_OK__NO_LOG(cond_)             CHECK_ELSE_RET__NO_LOG(cond_, STATUS_OK)

#define CHECK_ELSE_RET_STATUS_FAIL(cond_, fail_kind_, msg_, ...)          CHECK_ELSE_RET(cond_, STATUS_FAIL(fail_kind_), msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_FAIL__LOG_WRN(cond_, fail_kind_, msg_, ...) CHECK_ELSE_RET__LOG_WRN(cond_, STATUS_FAIL(fail_kind_), msg_, ##__VA_ARGS__)
#define CHECK_ELSE_RET_STATUS_FAIL__NO_LOG(cond_, fail_kind_)             CHECK_ELSE_RET__NO_LOG(cond_, STATUS_FAIL(fail_kind_))

#define CHECK_RES_ELSE_RET_STATUS_OK(res_, msg_, ...)          CHECK_ELSE_RET(res_.is_ok(), STATUS_OK, msg_, ##__VA_ARGS__)
#define CHECK_RES_ELSE_RET_STATUS_OK__LOG_WRN(res_, msg_, ...) CHECK_ELSE_RET__LOG_WRN(res_.is_ok(), STATUS_OK, msg_, ##__VA_ARGS__)
#define CHECK_RES_ELSE_RET_STATUS_OK__NO_LOG(res_)             CHECK_ELSE_RET__NO_LOG(res_.is_ok(), STATUS_OK)

#define CHECK_RES_ELSE_RET_STATUS_FAIL(res_, fail_kind_, msg_, ...)          CHECK_ELSE_RET(res_.is_ok(), STATUS_FAIL(fail_kind_), msg_, ##__VA_ARGS__)
#define CHECK_RES_ELSE_RET_STATUS_FAIL__LOG_WRN(res_, fail_kind_, msg_, ...) CHECK_ELSE_RET__LOG_WRN(res_.is_ok(), STATUS_FAIL(fail_kind_), msg_, ##__VA_ARGS__)
#define CHECK_RES_ELSE_RET_STATUS_FAIL__NO_LOG(res_, fail_kind_)             CHECK_ELSE_RET__NO_LOG(res_.is_ok(), STATUS_FAIL(fail_kind_))

#endif // COMMON_ERROR_HPP
