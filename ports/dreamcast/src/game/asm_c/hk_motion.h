/* Havok, the step of one rigid motion, shared by func_005D46C0 (bodies without contacts) and func_005D66B0 (after the solver).
 * motion: type +8, counter +9, rest counts +0xA / +0xC (u16), matrix +0x10 (columns), position +0x40, centre of mass before +0x50 (time at
 * the fourth) and now +0x60, rotation before +0x70 and now +0x80, local centre +0x90, turn of the step +0xA0, radius +0xB0, damping +0xB4,
 * limits' index +0xBC / +0xBD, rest class +0xBE, inverse inertia +0xC0, velocity +0xD0, angular +0xE0, two rest records +0xF0 / +0x110. */
#ifndef HK_MOTION_H
#define HK_MOTION_H
#include "hk_vu.h"
#define VMAX(M, w) (*FP(0x0081B710u + 4u * U8((M) + (w))))
extern "C" {
void hk_motion_move(u32 step, u32 M, f32 *v);   /* v: velocity, angular velocity (four each), clamped here */
void hk_motion_spin(u32 M, const f32 *L);       /* type 8: angular velocity from the angular momentum L, new matrix */
void hk_motion_clamp(u32 v, f32 m);             /* length of the vector at v at most m */
s32 hk_motion_rest(u32 info, u32 M, s32 best);  /* the counts for falling asleep; the smallest of best and this motion's */
}
/* out = matrix * v (0x54F760) */
IN void turned(u32 M, f32 x, f32 y, f32 z, f32 *o) {
    const f32 *a = FP(M + 0x10), *b = at(a, 4), *c = at(a, 8);
    for (int k = 3; k; k--) { f32 r = x * ld(a) + y * ld(b); r = r + z * ld(c); st(o, r); }
}
/* angular momentum from local angular velocity x, y, z */
IN void momentum(u32 M, f32 x, f32 y, f32 z, f32 *L) {
    const f32 *i = FP(M + 0xC0); const f32 a = divf(1.0f, ld(i)), b = divf(1.0f, ld(i)), c = divf(1.0f, ld(i));
    turned(M, x * a, y * b, z * c, L);
}
IN void reset(f32 *v) { cp4(v, FP(0x0076D680u)); }
/* both velocities inside the limits, or both reset */
IN void limited(f32 *v) {
    const f32 *l = FP(0x00776C60u); const f32 a = ld(l), b = ld(l), c = ld(l);
    if (!(fabsf(v[4]) < a && fabsf(v[5]) < b && fabsf(v[6]) < c && fabsf(v[0]) < a && fabsf(v[1]) < b && fabsf(v[2]) < c)) { reset(v); reset(v + 4); }
}
#endif
