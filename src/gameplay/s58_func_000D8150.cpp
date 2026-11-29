#include "common.h"
struct M { f32 m[16]; };
extern "C" M* func_000D8150(M* p, int mode, f32 c, f32 s) {
    f32* m = p->m;
    switch (mode) {
    case 0:
        m[0] = c; m[1] = s; m[2] = 0; m[3] = 0; m[4] = -s; m[5] = c; m[6] = 0;
        m[8] = 0; m[9] = 0; m[10] = 1.0f; m[12] = 0; m[13] = 0; m[14] = 0;
        break;
    case 2: {
        f32 ns = -s;
        f32 a, b;
        a = m[0]; b = m[4]; m[0] = c * a + s * b; m[4] = ns * a + c * b;
        a = m[1]; b = m[5]; m[1] = c * a + s * b; m[5] = ns * a + c * b;
        a = m[2]; b = m[6]; m[2] = c * a + s * b; m[6] = ns * a + c * b;
        break; }
    case 1: {
        f32 a, b;
        a = m[0]; b = m[1]; m[0] = a * c - b * s; m[1] = a * s + b * c;
        a = m[4]; b = m[5]; m[4] = a * c - b * s; m[5] = a * s + b * c;
        a = m[8]; b = m[9]; m[8] = a * c - b * s; m[9] = a * s + b * c;
        a = m[12]; b = m[13]; m[12] = a * c - b * s; m[13] = a * s + b * c;
        break; }
    default: p = 0; break;
    }
    return p;
}
