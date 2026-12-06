#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct R { s32 a; s32 type; char p8[8]; s32 v; char p14[0xC]; CVector vec; char p30[0x20]; };
struct S { char p[0x5C]; s32 f5C; };
extern "C" void* func_00164070();
extern "C" R func_00266320(void* p);
extern "C" void func_00364430(S* s) {
    R r = func_00266320(func_00164070());
    if (r.type == 0xD) s->f5C = r.v;
    else s->f5C = 0;
}
