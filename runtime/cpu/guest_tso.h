// SpeedBreaker runtime. GPL-3.0-or-later (see COPYING).
//
// SB_GUEST_TSO=ON (recomp/CMakeLists.txt; default for ProStreet): the recompiled
// code's guest memory accesses ordered as on x86 (total store order), not
// left to ARM64's weaker model. The games' lock-free handoffs between
// threads (Most Wanted's and Carbon's render queue: game/render_queue.cpp)
// have no barriers and rely on stores becoming visible in program order,
// which x86 and the 360 give and ARM64 doesn't. Aligned loads become
// load-acquires and aligned stores store-releases (ldapr/stlr: the
// instructions need natural alignment; an unaligned access stays plain).
// Force-included before ppc_context.h, whose macros are #ifndef'd.
//
// The acquire loads are most of the cost: ldapr takes ~3.5 ns on an M1 Pro
// where a plain load takes well under 1 ns (DH1's 4x4 matrix multiply: 210 ns
// a call ordered, 36 ns plain). A function in the recompiler config's
// tso_exempt list (pure math or copies, chosen by disassembly: no atomics,
// barriers or MMIO, no handoff of its own) declares a local
// `sbTsoExempt = true`, which hides the global below, and gets the plain
// volatile accesses of SB_GUEST_TSO=OFF. Its callers' ordered accesses still
// order it: what comes after an acquire load stays after it, what comes
// before a release store stays before it.
#pragma once
#include <cstdint>

inline constexpr bool sbTsoExempt = false;

template <typename T, bool Plain = false>
inline T SbGuestLoad(const uint8_t* p)
{
    if constexpr (Plain)
        return *reinterpret_cast<const volatile T*>(p);
    else if ((reinterpret_cast<uintptr_t>(p) & (sizeof(T) - 1)) == 0)
        return __atomic_load_n(reinterpret_cast<const T*>(p), __ATOMIC_ACQUIRE);
    else
        return *reinterpret_cast<const volatile T*>(p);
}

template <typename T, bool Plain = false>
inline void SbGuestStore(uint8_t* p, T v)
{
    if constexpr (Plain)
        *reinterpret_cast<volatile T*>(p) = v;
    else if ((reinterpret_cast<uintptr_t>(p) & (sizeof(T) - 1)) == 0)
        __atomic_store_n(reinterpret_cast<T*>(p), v, __ATOMIC_RELEASE);
    else
        *reinterpret_cast<volatile T*>(p) = v;
}

#define PPC_LOAD_U8(x) SbGuestLoad<uint8_t, sbTsoExempt>(base + (x))
#define PPC_LOAD_U16(x) __builtin_bswap16(SbGuestLoad<uint16_t, sbTsoExempt>(base + (x)))
#define PPC_LOAD_U32(x) __builtin_bswap32(SbGuestLoad<uint32_t, sbTsoExempt>(base + (x)))
#define PPC_LOAD_U64(x) __builtin_bswap64(SbGuestLoad<uint64_t, sbTsoExempt>(base + (x)))
#define PPC_STORE_U8(x, y) SbGuestStore<uint8_t, sbTsoExempt>(base + (x), uint8_t(y))
#define PPC_STORE_U16(x, y) SbGuestStore<uint16_t, sbTsoExempt>(base + (x), __builtin_bswap16(uint16_t(y)))
#define PPC_STORE_U32(x, y) SbGuestStore<uint32_t, sbTsoExempt>(base + (x), __builtin_bswap32(uint32_t(y)))
#define PPC_STORE_U64(x, y) SbGuestStore<uint64_t, sbTsoExempt>(base + (x), __builtin_bswap64(uint64_t(y)))
