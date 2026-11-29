#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct W { char b[16]; };
struct O2DBBF0 { s32 w0; s32 w4; f32 f8; char pC[4]; f32 x, y, z; char p1C[4]; f32 a, b, c; };
struct S2DBBF0 { f32 f0, f4, f8, fC; f32 a, b, c; s32 w1C; };
extern "C" s32 func_000F01E0(s32 a);
extern "C" void func_005182E0(void* d, s32 s);
extern "C" void func_001F9E20(void* d, void* s);
extern "C" C_0084A2C0 func_001DA790(void* a, void* b);
extern "C" C_0084A2C0 func_000DB420(void* a, C_0084A2C0& b);
extern "C" void func_001FA500(void* d, void* a, void* b);
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_002DBCE0(void* t);
extern "C" s32 D_00872CE8;
extern "C" void func_002DBBF0(O2DBBF0* t, s32 a1, S2DBBF0* s) {
    char l1[0x40];
    char l2[0x40];
    func_005182E0(l1, func_000F01E0(D_00872CE8));
    func_001F9E20(l2, l1);
    t->w0 = a1;
    t->w4 = s->w1C;
    t->f8 = s->fC;
    f32 z = s->f8, y = s->f4, x = s->f0;
    t->x = x;
    t->y = y;
    t->z = z;
    {
        C_0084A2C0 v1 = func_001DA790(l1, &t->x);
        C_0084A2C0 r = func_000DB420(&t->x, v1);
    }
    char l3[0x40];
    f32 c = s->c, b = s->b, a = s->a;
    t->a = a;
    t->b = b;
    t->c = c;
    func_001FA500(l3, (char*)s + 0x20, l2);
    func_001FA490((char*)t + 0x30, l3);
    func_002DBCE0(t);
}
