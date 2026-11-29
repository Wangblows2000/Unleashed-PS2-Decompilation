#include "common.h"
extern "C" void func_005189D0(int, f32*, f32*);
extern "C" void func_00517C80(f32* q, int a, int b, int c) {
    f32 sn, cs;
    f32 s1, c1, s2, c2, s3, c3;
    if (a == 0) { s1 = 0.0f; c1 = 1.0f; } else { func_005189D0(a >> 1, &sn, &cs); s1 = sn; c1 = cs; }
    if (b == 0) { s2 = 0.0f; c2 = 1.0f; } else { func_005189D0(b >> 1, &sn, &cs); s2 = sn; c2 = cs; }
    if (c == 0) { s3 = 0.0f; c3 = 1.0f; } else { func_005189D0(c >> 1, &sn, &cs); s3 = sn; c3 = cs; }
    q[0] = c3 * (c2 * s1) + s3 * (s2 * c1);
    q[1] = s3 * (-c2 * s1) + c3 * (s2 * c1);
    q[2] = s3 * (c2 * c1) - c3 * (s2 * s1);
    q[3] = c3 * (c2 * c1) + s3 * (s2 * s1);
}
