// near miss: 20/61, sqrt.s acts as scheduling barrier (inline asm in original?); load order
#include "common.h"
extern "C" f32 sqrtf(f32);
extern "C" void func_005189D0(s32 a, f32* s, f32* c);
extern "C" void func_00517030(f32* q, f32* v) {
    f32 len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    f32 s;
    f32 c;
    func_005189D0((s32)(10430.378f * len), &s, &c);
    if (len > 0.0f) {
        f32 inv = 1.0f / len;
        q[0] = inv * (s * v[0]);
        q[1] = inv * (s * v[1]);
        q[2] = inv * (s * v[2]);
        q[3] = c;
    } else {
        q[0] = 0.0f;
        q[1] = 0.0f;
        q[2] = 0.0f;
        q[3] = c;
    }
}
