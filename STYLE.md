# Style Guide

این سند قراردادهای کدنویسی پروژه‌ی Heal/Sure را ثبت می‌کند.

## Naming

<!-- S1 -->
### نام‌گذاری نوع‌ها با PascalCase

نام نوع‌ها را در کد پروژه با `PascalCase` بنویسید.

**Example:**
```cpp
struct CommFrame: NoDefaultCopy {
    U32         id{};
    const Char* data{};
};
```
`App/Interfaces/communication/channel.hpp:28`
<!-- /S1 -->

<!-- S2 -->
### اجزای نام namespace با حروف کوچک

همه‌ی اجزای نام `namespace` را با حروف کوچک بنویسید.

**Example:**
```cpp
namespace app::comm {
```
`App/Interfaces/communication/channel.hpp:22`
<!-- /S2 -->

## Layout

<!-- S4 -->
### واردکردن فایل‌های `.inl`

فایل `.inl` را فقط از طریق سربرگ متناظر وارد کنید و با بررسی نگهبان سربرگ، include مستقیم را با `#error` رد کنید.

**Example:**
```cpp
#if !defined(APP_COMMUNICATION_CHANNEL_HPP_)
    #error "Do not include this file directly"
#endif
```
`App/sources/communication/channel.inl:20`
<!-- /S4 -->