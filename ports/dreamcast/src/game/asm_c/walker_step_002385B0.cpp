/* func_002385B0: the walker moved by a step (at least 0.01), then to the foot of the point q on that stretch; without the
 * flag the step's sign follows the side of the normal that q is on. See path_walk.h. Test: tests/asm_c/test_pathwalk.sh. */
#include "path_walk.h"
extern "C" u32 func_002385B0(u32 w, u32 q_, u32 keep, f32 step) {
    if (__builtin_fabsf(step) < 0.01f) step = step <= 0.0f ? -0.01f : 0.01f;
    const u32 c = W(w + 8); const f32 from = F(c + 0x14);
    const V3 a = walker_out(w, v_get(c + 0x20)), q = v_get(q_);
    if (!keep && v_dot(v_sub(q, a), walker_dir(w, v_get(c + 0x40))) < 0.0f) step = step * -1.0f;
    const V3 b = walker_out(w, cursor_look(c, from + step));
    return cursor_move(c, (0.0f + from) + step * path_foot(a, b, q), false);
}
