#include "common.h"
struct Cnt { u16 a; u8 b; u8 c; Cnt(const Cnt& o) : a(o.a), b(o.b), c(o.c) {} };

struct Mtx;
struct P9369F0 {
    u8 pad0[0xC0];
    u8 mC0[0x235 - 0xC0];
    u8 state;
    u8 pad236[0x1468 - 0x236];
    f32 f1468;
    s32 f146C;
    Cnt c1470;
    void func_00936BD0(f32 dt);
    void func_00936C20(f32 dt);
    void func_00936CE0(f32 dt);
    void func_00936D20(f32 dt);
};
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx { f32 m[16]; Mtx(const void* s) { func_001FA490(this, s); } };
extern "C" void func_00937420(P9369F0* self);
extern "C" void func_001FA0D0(Mtx* m, f32 x, f32 y, f32 z);
extern "C" void* func_00109540(void* p, int n);
extern "C" void func_001FE260(void* p, Mtx* m);
extern "C" void func_00937240(P9369F0* self);
extern "C" void func_00937670(P9369F0* self);
extern "C" Cnt func_002F3800(Cnt* c, int);
extern "C" void func_009369F0(P9369F0* self, f32 dt) {
    void (P9369F0::*tbl[4])(f32) = { &P9369F0::func_00936BD0, &P9369F0::func_00936C20, &P9369F0::func_00936CE0, &P9369F0::func_00936D20 };
    (self->*tbl[self->state])(dt);
    func_00937420(self);
    for (u32 i = 0; i < 0x20; i++) {
        u8* e = (u8*)self + i * 0x90;
        s32 b = e[0x250] != 0;
        if (b) func_001FA490(e + 0x2A0, self->mC0);
    }
    Mtx m(self->mC0);
    func_001FA0D0(&m, 0.0f, 0.0f, 1.0f);
    func_001FE260(func_00109540(self, 0), &m);
    func_00937240(self);
    func_00937670(self);
    if (self->f146C == 1) {
        self->f1468 += dt;
        if (self->f1468 > 1.0f) {
            func_002F3800(&self->c1470, 0);
            self->f146C = 0;
        }
    }
}
