#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct R { char pad[4]; f32 lo; f32 hi; };
struct L { char pad0[4]; s32 n; char pad1[0xC]; char a[0xC]; char c[0xC]; char b[0xC]; char tail[8]; };
struct S { u8 b0; char pad[0xF]; char v10[0x10]; char v20[0x10]; char v30[0x10]; f32 f40; char pad44[4]; void* p48; R* p4C; void* p50; char pad54[0xC]; char m60[0x40]; char mA0[1]; };
extern "C" void func_00522C90(void*, void*, R*, f32);
extern "C" void func_00521D40(void*, void*);
extern "C" void func_00521DD0(void*, void*);
extern "C" void func_005334D0(L*, void*);
extern "C" C_0084A2C0 func_0025BDC0(void*, void*);
static inline f32 clampR(f32 f, R* r) {
    if (f < r->lo) f = r->lo;
    if (r->hi < f) f = r->hi;
    return f;
}
extern "C" void func_00351970(S* self, f32 f) {
    if (self->b0) {
        func_00522C90(self->p50, self->p48, self->p4C, clampR(f, self->p4C));
        func_00521D40(self->m60, self->p50);
        func_00521DD0(self->mA0, self->p50);
        L l;
        func_005334D0(&l, self->p50);
        func_0025BDC0(self->v10, l.a);
        func_0025BDC0(self->v20, l.b);
        func_0025BDC0(self->v30, l.c);
        self->f40 = 9.587378008291125e-05f * (f32)l.n;
    }
}
