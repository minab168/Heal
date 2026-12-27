/**
 * ============================================================================
 * @file       fixed_string
 * @brief      ${DESCRIPTION}
 * 
 * Part of the My Project
 * 
 * @author     emad
 * @date       2026-12-16
 * ============================================================================
 */


#ifndef COMMON_FIXED_STRING_HPP_
#define COMMON_FIXED_STRING_HPP_

#include "../Contribs/Sure/Common/Types/Primitives/Inc.hpp"


template<Size N>
class FixedString {
  public:
    Char data[N]{};

    constexpr FixedString(const Char (&str)[N]) noexcept {
        for (Size i = 0; i < N; ++i) {
            data[i] = str[i];
        }
    }

    constexpr operator const Char*() const noexcept {
        return data;
    }
};

#endif // COMMON_FIXED_STRING_HPP_
