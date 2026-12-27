/* func_002841E0 (project; f12 low, f13 high) -- src/gameplay: draws the scenes of a CSD project whose priority lies in [low, high), between the
 * texture list's begin 0x28CC20 and end 0x28CC60 (nested: only the outermost do something). In place here: the search 0x285A10 in the tree
 * of scenes { left, right, parent | colour, priority, scene handle }, the handle 0x2864C0 / 0x286540, the step 0xFEA60, begin and end.
 * Verification: tests/asm_c/test_csdtrack.sh (translation of the originals against this, host). */
#include "shared.h"
extern "C" u32 func_0028C810(void), func_0028CC90(u32), func_0028CCD0(u32);
static inline u32 held(u32 a) { const u32 p = W(a + 4); return p ? W(p) : 0; }
static u32 first_from(u32 tree, f32 k) {   /* the first node that is not below k; tree + 4 is the end */
    u32 r = tree + 4;
    for (u32 n = W(tree + 4); n;) if (F(n + 0xC) < k) n = W(n + 4); else { r = n; n = W(n); }
    return r;
}
extern "C" u32 func_002841E0(u32 s, f32 lo, f32 hi) {   /* argmask: 1 2 0 - */
    static dc_ic_t ic;
    if (!W(s + 0xC) || !held(s + 0x30)) return 0;
    u32 o = func_0028C810();
    if (!W(o)) func_0028CC90(o);
    W(o)++;
    u32 n = first_from(s + 0x20, lo);
    const u32 e = first_from(s + 0x20, hi);
    while (n != e) {
        const u32 c = held(n + 0x10);
        ((u32 (*)(u32, u32))mips_ic(&ic, W(W(c) + 0x24)))(c, s + 0x30);
        n = tree_step(n, 4);
    }
    o = func_0028C810();
    if (!--W(o)) func_0028CCD0(o);
    return 0;
}
