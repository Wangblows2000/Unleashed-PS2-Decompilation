/* func_00163B90 (CStateMachineBase_vfunc00: machine m, message msg): offers a message to the states, highest priority first; the
 * first state that answers ends it (result 1). Each priority's list of shared pointers is copied before the calls, since a state
 * may add or remove states. The original copies into a new list (one allocation and one tree step per state); here the copy
 * is an array on the stack. Same calls in the same order, same use counts during the calls.
 * Test: tests/asm_c/test_state.sh. */
#include "shared.h"
typedef u32 (*msg_t)(u32 obj, u32 msg);
extern "C" u32 func_00163B90(u32 m, u32 msg) {
    static dc_ic_t ic;
    for (u32 it = m + 0x24; it != W(m + 0x2C); it = tree_step(it, 0)) {
        const u32 node = tree_step(it, 0), end = node + 0x14;
        u32 n = 0, i = 0;
        for (u32 p = W(node + 0x18); p != end; p = W(p + 4)) n++;
        struct Ref { u32 obj, ref; } held[n + 1];
        for (u32 p = W(node + 0x18); p != end; p = W(p + 4), i++) { held[i].obj = W(p + 8); sh_hold(held[i].ref = W(p + 0xC)); }
        u32 taken = 0;
        for (i = 0; i < n && !taken; i++)
            if (held[i].obj) taken = ((msg_t)mips_ic(&ic, W(W(held[i].obj) + 0xC)))(held[i].obj, msg);
        for (i = 0; i < n; i++) sh_drop(held[i].ref);
        if (taken) return 1;
    }
    return 0;
}
