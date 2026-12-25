/* func_006372C0 (handler, agent track, input) -- Havok: collides every pair of an island's agent track (512-byte sectors, entry length at +3)
 * and gives contact points and times of impact to the listeners. Stops when the world's watchdog (0x872F64, function +0x68) says so.
 * The original runs an empty constructor over its 256 contact points each call. Its profiling stream is left out (never on).
 * Verification: tests/asm_c/test_hkbox.sh (translated original against this, host). */
#include "hk_call.h"
struct found { u32 end, track, pad[2]; u32 pts[256 * 12]; u32 pad2[8]; f32 toi; u32 pad3[4]; u32 n1, n2, pad4[13]; u32 n3, pad5[3]; } __attribute__((aligned(16)));
static_assert(__builtin_offsetof(found, toi) == 0x3030 && __builtin_offsetof(found, n1) == 0x3044 && __builtin_offsetof(found, n3) == 0x3080, "layout");
extern "C" void func_005FFB40(u32, u32, u32); extern "C" void func_00637810(u32, u32, u32);
typedef u32 (*fn2)(u32, u32);
extern "C" void func_006372C0(u32 self, u32 track, u32 in) {   /* argmask: 3 0 0 - */
#ifdef __sh__
    found f; uint8_t go[4];
#else
    static found f; static uint8_t go[4];   /* host test: below 4 GB */
#endif
    const f32 none = fl(0x7F7FFFEEu); const u32 t = track + 0x5C;   /* sectors: +0 bytes used in the last, +4 list, +8 number */
    f.n1 = f.n2 = 0; f.toi = none; f.track = track;
    for (u32 i = 0; (s32)i < (s32)U32(t + 8); ) {
        u32 e = U32(U32(t + 4) + 4 * i); i++;
        const u32 end = e + (i == U32(t + 8) ? U32(t) : 0x200);
        for (; e < end; e += U8(e + 3)) {
            const u32 mgr = U32(e + 8), a = U32(e + 0x10), b = U32(e + 0x14);
            __builtin_prefetch((void *)(uintptr_t)mgr); __builtin_prefetch((void *)(uintptr_t)(e + 0x80));
            const u32 q = U32(in) + ((u32)*(signed char *)(uintptr_t)(e + 0xC) << 6) + 0x1AA0;
            U32(in + 0x60) = q; U32(in + 0x10) = U32(q + 0x10);
            f.end = P(f.pts); f.toi = none; f.n3 = 0;
            func_005FFB40(e, in, P(&f));
            const u32 w = U32(0x00872F64u); ((fn2)VSLOT(w, 0x68))(P(go), w);
            if (!go[0] || U32(w + 4) == 1) { U32(w + 4) = 1; return; }
            if (f.end != P(f.pts)) { const u32 m = U32(e + 8); ((fn5)VSLOT(m, 0x20))(m, a, b, in, P(&f)); }
            if (f.toi != none) func_00637810(self, P(&f), e);
        }
    }
}
