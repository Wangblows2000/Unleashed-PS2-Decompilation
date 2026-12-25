/* func_00238880: the distance of the path point nearest to q, looked for from r before to r behind the cursor in steps; the
 * cursor is put back. The original samples tangent and normal at every step and sends them through the matrix for nothing: here they are
 * sampled once, at the end. Each point looked at goes to the debug list at 0x885630 (64 entries), as there. See path_walk.h. Test: tests/asm_c/test_pathwalk.sh. */
#include "path_walk.h"
extern "C" f32 func_00238880(u32 w, u32 q_, f32 r, f32 step) {
    const u32 c = W(w + 8); const f32 home = F(c + 0x14); const V3 q = v_get(q_);
    f32 at = home - r, end = home + r, best = 0.0f, near_ = 0x1.fffffep+127f, len = 0.0f;
    if (!(0.0f <= at)) at = 0.0f;
    const u32 on = W(c + 4), p = on ? CUR_PATH(c) : 0; const bool known = on && PATH_KNOWN(p);
    if (known) len = F(p + 0x10); else if (on) { static dc_ic_t ic; len = ((f32 (*)(u32))mips_ic(&ic, W(W(p) + 0x14)))(p); }
    if (len < end) end = len;
    cursor_move(c, at, false);
    bool stale = false;
    while (at < end) {
        V3 a = walker_out(w, v_get(c + 0x20)), b = { 0.0f, 0.0f, 0.0f };
        const s32 k = (s32)W(0x0087325Cu);
        if (k < 0x40) { v_put(0x00885630u + 16 * k, a); W(0x0087325Cu) = k + 1; }
        f32 here = F(c + 0x14);
        if (known) {
            const f32 t = path_fold(p, here + step);
            if (here != t) { F(c + 0x14) = t; if (W(p + 0xC)) { V3 v; path_spot(p, t, &v); v_put(c + 0x20, v); stale = true; } }
        } else if (on) cursor_move(c, here + step, false);
        if (on) b = v_get(c + 0x20);
        b = walker_out(w, b);
        const f32 u = path_foot(a, b, q);
        if (0.0f < u && u < 1.0f) { here = (0.0f + at) + step * u; a = walker_out(w, cursor_look(c, here)); }
        else if (!(u < 1.0f)) { here = F(c + 0x14); a = b; }
        const f32 d = v_len(v_sub(a, q));
        if (d < near_) { near_ = d; best = here; }
        at = F(c + 0x14);
    }
    cursor_move(c, home, stale);
    return best;
}
