#include "common.h"
struct M { f32 m[16]; };
extern "C" M* func_000D7EB0(M* p, int mode, f32 c, f32 s) {
    f32* m = p->m;
    switch (mode) {
    case 0:
        m[0] = 1.0f; m[1] = 0; m[2] = 0; m[3] = 0; m[4] = 0; m[5] = c; m[6] = s;
        m[8] = 0; m[9] = -s; m[10] = c; m[12] = 0; m[13] = 0; m[14] = 0;
        break;
    case 2: {
        f32 ns = -s;
        f32 a, b;
        a = m[4]; b = m[8]; m[4] = c * a + s * b; m[8] = ns * a + c * b;
        a = m[5]; b = m[9]; m[5] = c * a + s * b; m[9] = ns * a + c * b;
        a = m[6]; b = m[10]; m[6] = c * a + s * b; m[10] = ns * a + c * b;
        break; }
    case 1: {
        f32 a, b;
        a = m[1]; b = m[2]; m[1] = a * c - b * s; m[2] = a * s + b * c;
        a = m[5]; b = m[6]; m[5] = a * c - b * s; m[6] = a * s + b * c;
        a = m[9]; b = m[10]; m[9] = a * c - b * s; m[10] = a * s + b * c;
        a = m[13]; b = m[14]; m[13] = a * c - b * s; m[14] = a * s + b * c;
        break; }
    default: p = 0; break;
    }
    return p;
}
