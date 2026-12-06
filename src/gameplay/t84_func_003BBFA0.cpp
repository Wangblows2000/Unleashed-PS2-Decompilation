#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
struct V3 { f32 x, y, z; V3() {} };
struct E { f32 x, y, z, w; E& operator=(const V3& v) { x = v.x; y = v.y; z = v.z; return *this; } };
struct Q { f32 v[4]; };
struct M { u8 b[0x40]; };
struct S { u8 p[0x10]; u8 m10[0x14]; E* arr; };
extern "C" u32 D_00871D18;
extern "C" f32 D_00871D28;
extern "C" s32 D_008734AC;
extern "C" CVector func_0016F6D0(void* p, f32 k);
extern "C" void func_001F8AC0(Q* q, void* axis, s32 ang);
extern "C" void func_001F8A30(M* m, Q* q);
extern "C" CVector func_001FA590(M* m, CVector* q);
extern "C" CVector func_000ED300(void* a, CVector* b);
extern "C" V3 func_001F97A0(CVector* w);
extern "C" void func_003BC0C0(void* self, S* s);
extern "C" void func_003BBFA0(void* self, S* s, void* axis, void* p) {
    CVector q = func_0016F6D0(p, D_00871D28);
    for (u32 i = 0; i < D_00871D18; i++) {
        Q a;
        func_001F8AC0(&a, axis, (s32)(182.04443359375f * (f32)(s32)(i * D_008734AC)));
        M m;
        func_001F8A30(&m, &a);
        CVector r = func_001FA590(&m, &q);
        CVector w = func_000ED300(s->m10, &r);
        s->arr[i] = func_001F97A0(&w);
    }
    func_003BC0C0(self, s);
}
