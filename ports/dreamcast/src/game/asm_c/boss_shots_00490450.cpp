/* func_00490450 (controller, place): the shots of Egg Raybird (CSonicBossShotController; up to 64 made at the start) follow the boss's place.  The body of
 * a shot that is not flying has its collision off (0x23AF90 (.., 0): when it is made, at the end of its life 0x48F910, at 0x4905A0) and stays where it is: its
 * start 0x48FB20 puts it at the place kept here before the collision goes on.  Controller: { shots + 0x10, number + 0x14 }; shot: { bodies + 0x4C, place + 0x1E0, own
 * place + 0x220, number of its body + 0x260 }; body: { collision on + 0x18, moved by forces + 0x28 (0x1FBDD0 wakes it with its gravity) }.  Test: tests/asm_c/test_bossshots.sh. */
#include "shared.h"
extern "C" u32 func_001FA490(u32, u32), func_001FA500(u32, u32, u32), func_001F9D00(u32, u32), func_001F9D70(u32, u32), func_002013C0(u32, u32, u32), func_00200A70(u32, u32);
struct alignas(32) mat { f32 m[16]; };
extern "C" u32 func_00490450(u32 c, u32 at) {   /* argmask: 2 0 0 - */
    const u32 n = W(c + 0x14);
    for (u32 i = 0; i < n; i++) {
        const u32 o = W(W(c + 0x10) + 4 * i), h = W(o + 0x4C);
        func_001FA490(o + 0x1E0, at);
        if (!h) continue;
        volatile u32 key = W(o + 0x260), it;
        func_002013C0((u32)(uintptr_t)&it, h + 4, (u32)(uintptr_t)&key);
        if (it == h + 8) continue;
        const u32 b = W(it + 0x10);
        if (!B(b + 0x18) && !W(b + 0x28)) continue;
        mat m, u; f32 v[4];
        const u32 a = (u32)(uintptr_t)&m, t = (u32)(uintptr_t)&u, p = (u32)(uintptr_t)v;
        func_001FA490(a, 0x007C2DE0);
        func_001FA500(t, o + 0x1E0, o + 0x220);
        func_001F9D00(p, t);
        func_001F9D70(a, p);
        func_00200A70(b, a);
    }
    return 0;
}
