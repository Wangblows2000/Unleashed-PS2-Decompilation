#include "common.h"
struct O { char pad[0x2C]; f32 a; f32 b; char pad2[0x7C - 0x34]; u32 f2; };
struct R { char pad[0xC]; O* o; };
extern "C" void func_0028F5D0(f32*, f32*);
extern "C" R* CsdmScene_GetOrCreateMotionPattern(void*);
extern "C" void func_00287E30(void* t, f32 x, f32 y) {
    func_0028F5D0(&x, &y);
    f32 xx;
    f32 yy;
    yy = y;
    xx = x;
    R* r = CsdmScene_GetOrCreateMotionPattern(t);
    r->o->a = xx;
    r->o->b = yy;
    r->o->f2 &= ~2;
    r->o->f2 &= ~4;
    r->o->f2 &= ~0x80000;
}
