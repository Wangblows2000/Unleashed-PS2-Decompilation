#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { f32 m[16]; };
struct E { f32 f; char pad[0x18]; };
struct S { char pad0[0xC0]; char vC0[0x1A0 - 0xC0]; s32 n1A0; };
extern "C" u8 D_007C2DE0[];
extern "C" E D_007E99FC[];
extern "C" void func_001FA490(void* d, const void* s);
extern "C" C_0084A2C0 func_001F9CF0(void* p);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 f);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001F9D70(M* m, const C_0084A2C0& v);
extern "C" s32 func_00359560(M* out, S* s) {
    M m;
    func_001FA490(&m, D_007C2DE0);
    C_0084A2C0 a = func_001F93C0(func_001F9CF0(s->vC0));
    C_0084A2C0 b = func_000ED2F0(func_001F9D00(s->vC0), func_0016F6D0(a, D_007E99FC[s->n1A0].f));
    func_001F9D70(&m, b);
    func_001FA490(out, &m);
    return 0;
}
