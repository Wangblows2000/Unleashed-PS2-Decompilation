/* func_005924C0 (MOPP shape, box, keys, most keys) -- Havok: the keys of the triangles whose tree cells touch the box: the box cut to the
 * tree's range, then func_00631CE0. Returns their number.
 * Verification: tests/asm_c/test_hkagents.sh (translated original against this, host). */
#include "hk_call.h"
extern "C" { u32 func_00631CE0(u32, u32, u32, u32); u32 func_00552AF0(u32, u32, u32, u32); }
extern "C" u32 func_005924C0(u32 s, u32 bb, u32 keys, u32 most) {   /* argmask: 4 0 0 - */
    struct { u32 q[16]; f32 box[8]; u32 code[12]; u32 out[4]; } w __attribute__((aligned(16)));
    const f32 *o = FP(s + 0x20), *b = FP(bb); const f32 range = divf(16777216.0f, o[3]);
    w.code[8] = U32(s + 0x14); w.code[9] = w.code[10] = U32(s + 0x18);
    for (int i = 0; i < 4; i++) {
        const f32 lo = *o++, hi = lo + range, l = b[0], h = b[4]; b++;
        *(f32 *)&w.code[4 + i] = lo; w.box[i] = lo <= l ? l : lo; w.box[4 + i] = hi < h ? hi : h;
    }
    w.out[0] = keys; w.out[1] = 0; w.out[2] = most | 0x80000000u;
    func_00631CE0(P(w.q), P(w.code), P(w.box), P(w.out));
    const u32 n = U32(w.q[0] + 4);
    if (!(w.out[2] & 0x80000000u)) func_00552AF0(U32(0x872F58), w.out[0], (w.out[2] & 0x3FFFFFFFu) * 4, 0x16);
    return n;
}
