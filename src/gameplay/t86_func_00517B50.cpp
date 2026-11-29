#include "common.h"
extern "C" void func_005189D0(s32, f32*, f32*);
extern "C" void func_00517B50(f32* q, s32 a, s32 b, s32 c) {
    f32 s, co;
    f32 sa, ca, sb, cb, sc, cc;
    if (a == 0) { sa = 0.0f; ca = 1.0f; } else { func_005189D0(a >> 1, &s, &co); sa = s; ca = co; }
    if (b == 0) { sb = 0.0f; cb = 1.0f; } else { func_005189D0(b >> 1, &s, &co); sb = s; cb = co; }
    if (c == 0) { sc = 0.0f; cc = 1.0f; } else { func_005189D0(c >> 1, &s, &co); sc = s; cc = co; }
    f32 t4, t3, t2, t1;
    t4 = cb * cc;
    t3 = sb * cc;
    t2 = sb * sc;
    t1 = cb * sc;
    q[0] = t4 * sa + t2 * ca;
    q[1] = t3 * ca + t1 * sa;
    q[2] = -t3 * sa + t1 * ca;
    q[3] = t4 * ca - t2 * sa;
}
