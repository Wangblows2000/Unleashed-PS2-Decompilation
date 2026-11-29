#include "common.h"
struct M40 { char b[0x40]; } __attribute__((aligned(16)));
struct M10 { char b[0x10]; } __attribute__((aligned(16)));
extern "C" void func_001FA490(void* a, void* b);
extern "C" void func_001FA500(void* d, void* a, void* b);
extern "C" void func_0023B040(void* o, s32 i, void* m);
extern char D_007C2DE0[];
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* a);
extern "C" void func_001F9D70(void* d, const C_0084A2C0& a);
struct S1 { char pad1[0x1E0]; char m1e0[0x40]; char m220[0x40]; s32 i260; };
struct L { char pad[0x10]; S1** arr; u32 n; };
extern "C" void func_00490450(L* self, void* a1) {
    M40 m;
    M40 u;
    for (u32 i = 0; i < self->n; i++) {
        S1* o = self->arr[i];
        func_001FA490(o->m1e0, a1);
        func_001FA490(&m, D_007C2DE0);
        func_001FA500(&u, o->m1e0, o->m220);
        func_001F9D70(&m, func_001F9D00(&u));
        func_0023B040(o, o->i260, &m);
    }
}
