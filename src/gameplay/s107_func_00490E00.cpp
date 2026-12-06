#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct V { char pad[0x94]; f32 x; f32 y; };
extern "C" void* func_00164070(void* a);
extern "C" V* func_0016E100(void* a);
extern "C" void* func_0016E820(void* a);
extern "C" s32 func_00100740(void* a, s32 b);
extern "C" void func_001F94C0(void* a);
extern "C" f32 func_001646F0(void* a);
extern "C" CVector func_0016F6D0(void* a, f32 f);
extern "C" void func_0016E840(void* a, const CVector& b);
extern s32 D_00872414;
extern "C" void func_00490E00(void* self) {
    void* s1 = func_00164070(self);
    V* v = func_0016E100(func_00164070(self));
    CVector loc(v->x, v->y, 0.0f);
    s32 g = *(volatile s32*)&D_00872414;
    if (func_00100740(func_0016E820(s1), g) == 0) func_001F94C0(&loc);
    f32 ang = func_001646F0(self);
    CVector r = func_0016F6D0(&loc, ang);
    func_0016E840(s1, r);
}
