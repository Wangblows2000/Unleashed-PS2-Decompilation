/* func_001688A0 (task holder h, step { f32 dt, u32 frame } by value): runs the tasks of the list at + 0x2C and of the tree at + 0x1C;
 * a task that answers 0 gets its end call and leaves. Test: tests/asm_c/test_state.sh. */
#include "shared.h"
extern "C" { u32 func_001690E0(u32 out, u32 list, u32 it), func_00169360(u32 tree, u32 it); u32 func_001688A0(u32 h, u32 dt, u32 frame); }
static __attribute__((noinline)) bool run(u32 obj, f32 dt) {   /* false: ended now */
    static dc_ic_t ic[2];
    if (B(obj + 0x10)) return true;
    F(obj + 0xC) = F(obj + 0xC) + dt;
    if (((u32 (*)(u32))mips_ic(&ic[0], W(W(obj) + 0x10)))(obj)) return true;
    ((u32 (*)(u32))mips_ic(&ic[1], W(W(obj) + 0xC)))(obj);
    return false;
}
u32 func_001688A0(u32 h, u32 dt_, u32 frame) {   /* the 64-bit register argument in two words */
    const union { u32 u; f32 f; } dt = { dt_ };
    W(h + 0x14) = dt.u; W(h + 0x18) = frame;
    for (u32 p = W(h + 0x34); p != h + 0x30;) {
        u32 it = p, out; const u32 ref = W(p + 0xC), obj = W(p + 8);
        sh_hold(ref);
        p = W(p + 4);
        if (!run(obj, dt.f)) func_001690E0((u32)(uintptr_t)&out, h + 0x2C, (u32)(uintptr_t)&it);
        sh_drop(ref);
    }
    for (u32 p = W(h + 0x28); p != h + 0x20;) {
        u32 it = p; const u32 ref = W(p + 0x1C), obj = W(p + 0x18);
        sh_hold(ref);
        p = tree_step(p, 4);
        if (!run(obj, dt.f)) func_00169360(h + 0x1C, (u32)(uintptr_t)&it);
        sh_drop(ref);
    }
    return 0;
}
