#ifndef CORE_H
#define CORE_H

#include <stdint.h>

using s8 = int8_t;
using u8 = uint8_t;
using s16 = int16_t;
using u16 = uint16_t;
using s32 = int32_t;
using u32 = uint32_t;
using s64 = int64_t;
using u64 = uint64_t;

using f32 = float;
using f64 = double;

using usize = size_t;
using ssize = ptrdiff_t;

template <typename F> struct ScopeGuard {
    F fn;
    bool active = true;

    explicit ScopeGuard(F f) : fn(std::move(f)) {}

    ~ScopeGuard() {
        if (this->active) {
            fn();
        }
    }

    // Prevent accidental copying
    ScopeGuard(const ScopeGuard &) = delete;
    ScopeGuard &operator=(const ScopeGuard &) = delete;

    // Allow moving
    ScopeGuard(ScopeGuard &&other) noexcept
        : fn(std::move(other.fn)), active(std::exchange(other.active, false)) {}

    void dismiss() noexcept { active = false; }
};

#define CONCAT_IMPL(a, b) a##b
#define CONCAT(a, b) CONCAT_IMPL(a, b)
#define defer ScopeGuard CONCAT(_defer_, __LINE__) = [&]()

#endif