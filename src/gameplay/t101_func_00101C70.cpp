#include "common.h"
struct E { char p0[0x70]; f32 f70[4]; f32 f80[4]; f32 f90[3]; char p9C[4]; f32 fA0[3]; char pAC[0x14]; };
struct O {
    char p0[8]; s32 f8; char pC[0x14]; char f20[0x64]; s32 f84; s32 f88; char p8C[4];
    f32 f90[4]; char pA0[0x20]; f32 fC0[3]; char pCC[0x5C]; s32 f128; E* f12C;
};
extern "C" u8 D_0087F750[];
extern "C" void func_000FF060();
extern "C" void func_000FEE90(E*);
extern "C" void func_000FEDA0(void*);
extern "C" void func_00101590(void*, f32*, s32, s32, s32*);
extern "C" void func_000FEE50(void*);
extern "C" void func_00101120(void*, void*, void*, f32*, f32*, s32, s32);
extern "C" void func_000FF050();
extern "C" void func_00101C70(void* ctx, O* o, void* a2, void* a3) {
    for (s32 i = 0; i < o->f128; i++) {
        s32 k;
        f32 a[4];
        f32 b[4];
        func_000FF060();
        func_000FEE90(&o->f12C[i]);
        func_000FEDA0(o->f20);
        E* e = &o->f12C[i];
        a[0] = e->f80[0] + o->f90[0] * e->f70[0];
        a[1] = e->f80[1] + o->f90[1] * e->f70[1];
        a[2] = e->f80[2] + o->f90[2] * e->f70[2];
        a[3] = e->f80[3] + o->f90[3] * e->f70[3];
        func_00101590(ctx, a, o->f84, o->f88, &k);
        e = &o->f12C[i];
        b[0] = e->fA0[0] + o->fC0[0] * e->f90[0];
        b[1] = e->fA0[1] + o->fC0[1] * e->f90[1];
        b[2] = e->fA0[2] + o->fC0[2] * e->f90[2];
        func_000FEE50(D_0087F750);
        func_00101120(ctx, a2, a3, a, b, o->f8, k);
        func_000FF050();
    }
}
