/* func_00161D50 (state machine m, step { f32 dt, u32 frame }): empties the list of ended states, moves the running transition on,
 * then updates every state (from the last of each priority's list to the first) and removes empty priorities.
 * Test: tests/asm_c/test_state.sh. */
#include "shared.h"
extern "C" {
u32 func_000F9970(u32 out, u32 list, u32 first, u32 last), func_001661C0(u32 tree, u32 it), func_00164CD0(u32 t, u32 out, f32 dt), func_00164F90(u32 t, u32 step);
u32 func_00161D50(u32 m, u32 step) {
    static dc_ic_t ic;
    if (W(m + 0x4C) != m + 0x48) { u32 out, last = m + 0x48, first = W(m + 0x4C); func_000F9970((u32)(uintptr_t)&out, m + 0x44, (u32)(uintptr_t)&first, (u32)(uintptr_t)&last); }
    F(m + 0x3C) = F(step); W(m + 0x40) = W(step + 4);
    F(m + 0x38) = F(m + 0x38) + F(step);
    if (W(m + 0x50)) {
        u32 s[2] = { 0, 0 };
        const u32 on = func_00164CD0(W(m + 0x50), (u32)(uintptr_t)s, F(step)) & 0xFF;
        sh_drop(s[1]);
        if (!on) { const u32 ref = W(m + 0x54); W(m + 0x50) = 0; W(m + 0x54) = 0; sh_drop(ref); }
        func_00164F90(W(m + 0x50), step);
    }
    for (u32 node = W(m + 0x2C); node != m + 0x24;) {
        if (!W(node + 0x10)) { u32 e = node; node = tree_step(node, 4); func_001661C0(m + 0x20, (u32)(uintptr_t)&e); continue; }
        for (u32 at = node + 0x14; at != W(node + 0x18); at = W(at)) {
            const u32 p = W(at), obj = W(p + 8), ref = W(p + 0xC);
            sh_hold(ref);
            if (!B(obj + 0x10) && !B(obj + 0x20)) {   /* not ended, not held */
                F(obj + 0xC) = F(obj + 0xC) + F(m + 0x3C);
                ((u32 (*)(u32))mips_ic(&ic, W(W(obj) + 0x1C)))(obj);
                sh_drop(ref);
                if (at == W(node + 0x18)) break;
            } else {
                const bool first = at == W(node + 0x18);
                sh_drop(ref);
                if (first) break;
            }
        }
        node = tree_step(node, 4);
    }
    return 0;
}
}
