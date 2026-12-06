#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct Q { f32 m[16]; };
struct A { s32 f0; s32 f4; };
struct O { s16 f0; s16 f2; char pad[0x1C]; CVector v; };
extern "C" Q func_00527A30(s32 a, s32 b, s32 c, s32 d);
extern "C" CVector func_001F9D00(const Q& q);
extern "C" CVector func_000DB420(CVector* self, const CVector& v);
extern "C" CVector func_000ED2F0(CVector* self, const CVector& v);
extern "C" f32 func_001F93B0(const CVector* v);
extern s32 D_0087F7B0[];
extern s32 D_0087F7BC[];
extern "C" void func_00114DE0(O* o, A* a, s32 b, s32 c) {
    const Q& q = func_00527A30(a->f4, o->f2, b, c);
    func_000DB420(&o->v, func_001F9D00(q));
    if (D_0087F7B0[0] == 0x42 && D_0087F7BC[0] == 0) {
        CVector k(-2.60843992233276367f, 0.0f, 0.0f);
        CVector r(func_000ED2F0(&o->v, k));
        if (func_001F93B0(&r) < 1.0f) {
            o->v.y = o->v.z = 1000.0f;
        }
    }
}
