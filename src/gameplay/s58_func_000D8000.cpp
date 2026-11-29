#include "common.h"
struct M { f32 m[16]; };
extern "C" M* func_000D8000(M* p, int mode, f32 c, f32 s) {
    f32* m = p->m;
    switch (mode) {
    case 0:
        m[0] = c; m[1] = 0; m[2] = -s; m[3] = 0; m[4] = 0; m[5] = 1.0f; m[6] = 0;
        m[8] = s; m[9] = 0; m[10] = c; m[12] = 0; m[13] = 0; m[14] = 0;
        break;
    case 2: {
        f32 a, b;
        a = m[0]; b = m[8]; m[0] = c * a - s * b; m[8] = s * a + c * b;
        a = m[1]; b = m[9]; m[1] = c * a - s * b; m[9] = s * a + c * b;
        a = m[2]; b = m[10]; m[2] = c * a - s * b; m[10] = s * a + c * b;
        break; }
    case 1: {
        f32 ns = -s;
        f32 a, b;
        a = m[0]; b = m[2]; m[0] = c * a + s * b; m[2] = ns * a + c * b;
        a = m[4]; b = m[6]; m[4] = c * a + s * b; m[6] = ns * a + c * b;
        a = m[8]; b = m[10]; m[8] = c * a + s * b; m[10] = ns * a + c * b;
        a = m[12]; b = m[14]; m[12] = c * a + s * b; m[14] = ns * a + c * b;
        break; }
    default: p = 0; break;
    }
    return p;
}
