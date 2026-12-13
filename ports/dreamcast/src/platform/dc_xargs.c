/* GCC-ABI entries for translated functions that take stack arguments (args 9+), called from decomp C/C++.
 *
 * A translated function reads arguments 9+ from the MIPS caller's outgoing area: 8-byte EABI slots at the address
 * the translated caller publishes in dc_mips_argsp just before the call. A decomp (GCC) caller passes the same
 * arguments packed as 4-byte words on the SH-4 stack after args 5-8 and never sets dc_mips_argsp, so the callee
 * copied stale stack memory and ran with garbage arguments (e.g. s121_func_00536000 -> func_005388B0, 17 args).
 * src/game/include/common.h renames these callees to NAME__gcc for decomp units; the entry below takes the GCC
 * layout (8 integer + 8 float register-class params, then the stack words), rebuilds the MIPS slot area and calls
 * the translated body. 16 stack words are accepted: words beyond the caller's real arguments are read from its
 * frame (valid stack memory) and never used by the callee. Integer-only extra arguments (all current callers). */
#include <stdint.h>
extern volatile uint32_t dc_mips_argsp;
#define P8 uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
           float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define A8 a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define PS uint32_t s0, uint32_t s1, uint32_t s2, uint32_t s3, uint32_t s4, uint32_t s5, uint32_t s6, uint32_t s7, \
           uint32_t s8, uint32_t s9, uint32_t s10, uint32_t s11, uint32_t s12, uint32_t s13, uint32_t s14, uint32_t s15
#define XARGS(name)                                                                                                   \
    extern uint32_t name(P8);                                                                                         \
    uint32_t name##__gcc(P8, PS);                                                                                     \
    uint32_t name##__gcc(P8, PS) {                                                                                    \
        const uint32_t w[16] = { s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, s12, s13, s14, s15 };              \
        uint64_t slot[16] __attribute__((aligned(16)));                                                               \
        for (int i = 0; i < 16; i++) slot[i] = (uint64_t)(int64_t)(int32_t)w[i];                                      \
        uint32_t saved = dc_mips_argsp; dc_mips_argsp = (uint32_t)(uintptr_t)slot;                                     \
        uint32_t r = name(A8);                                                                                        \
        dc_mips_argsp = saved; return r;                                                                              \
    }
XARGS(func_00226FC0)
XARGS(func_002AF480)
XARGS(func_002C4CE0)
XARGS(func_005076B0)
XARGS(func_0051D070)
XARGS(func_005388B0)
XARGS(func_0022D450)   /* CForwardPathControllerSingleOffset_Construct: decomp callers use that name (xargs.h) */
/* 13-argument Havok class-record constructor, called from the decomp static initialiser src/sinit/func_0083E5D0.cpp
 * as CC_00553B30::CC_00553B30(...) (args 9-13 = members, nmembers, defaults, attributes, flags). The mangled name is
 * a syms.ld alias, pointed here by tools/gamelink.py (xargs.h). Without the entry the body read its stack args through
 * whatever dc_mips_argsp held: garbage records up to b55, a NULL read at boot since translator round 5 (b56). */
XARGS(func_00553B30)
