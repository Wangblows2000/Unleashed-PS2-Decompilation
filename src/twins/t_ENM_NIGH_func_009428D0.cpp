/*
 * func_009428D0 -- PS2ROOT/BIN/ENM_DAY.BIN, runtime 0x008D1410, 168 bytes (enemy overlay, gameplay).
 * Angle test: x = a / 2 + func_00941B30(this, a) (float result), wrapped into [0, 360] with two while loops,
 * then returns x < a. MW emits three nops between c.cond.s and bc1 in these loop tests (not in straight-line
 * compares), and `x > 360` as c.le.s + bc1f back-edge. The argument lives in callee-saved $f20 across the call.
 * Register-proven: this $a0 (passed through), a in $f12, func_00941B30 returns a float, bool return in $v0.
 * Names TENTATIVE.
 */
#include "common.h"
extern "C" f32 func_00941B30(void* self, f32 a);
extern "C" bool func_009428D0(void* self, f32 a) {
    f32 x = a / 2.0f + func_00941B30(self, a);
    while (x > 360.0f) {
        x -= 360.0f;
    }
    while (x < 0.0f) {
        x += 360.0f;
    }
    return x < a;
}
