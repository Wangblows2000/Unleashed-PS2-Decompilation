#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct M { f32 m[16]; };
struct E { f32 f; char pad[0x18]; };
struct S { char pad0[0xC0]; char vC0[0x1A0 - 0xC0]; s32 n1A0; };
extern "C" u8 D_007C2DE0[];
extern "C" E D_007E99FC[];
extern "C" void func_001FA490(void* d, const void* s);
extern "C" CVector func_001F9CF0(void* p);
extern "C" CVector func_001F93C0(const CVector& v);
extern "C" CVector func_001F9D00(void* p);
extern "C" CVector func_0016F6D0(const CVector& v, f32 f);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" void func_001F9D70(M* m, const CVector& v);
extern "C" s32 func_00359560(M* out, S* s) {
    M m;
    func_001FA490(&m, D_007C2DE0);
    CVector a = func_001F93C0(func_001F9CF0(s->vC0));
    CVector b = func_000ED2F0(func_001F9D00(s->vC0), func_0016F6D0(a, D_007E99FC[s->n1A0].f));
    func_001F9D70(&m, b);
    func_001FA490(out, &m);
    return 0;
}
