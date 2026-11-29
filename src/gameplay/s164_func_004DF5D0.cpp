#include "common.h"
struct N { char pad[0x14]; s32 n14; };
struct A20 { char b[0x20]; };
struct A18 { char b[0x18]; };
struct A28 { char b[0x28]; };
struct Self {
    char pad[0x1A8];
    A20 a[3];
    A18 b[3];
    A28 c[2];
};
extern "C" s16 D_00813D90[];
extern "C" void* func_001F7D20(s32 a);
extern "C" N* func_000FDA10(void* p, s32 i);
extern "C" void func_003D7B70(A20* a, s32 n, s32 f);
extern "C" void func_000DA540(A18* b, A20* a, N* n);
extern "C" void func_003D7F10(A28* c, A20* a, s32 f);
extern "C" void func_003D8080(A28* c, s32 a, s32 n);
extern "C" void func_003D82B0(A28* c, s32 a);
extern "C" void func_003D83D0(A28* c, f32 f);
extern "C" void func_004DF5D0(Self* self) {
    s32 idx[2] = { 0, 1 };
    void* r = func_001F7D20(D_00813D90[0]);
    s32 i;
    for (i = 0; i < 2; i++) {
        s32 n = func_000FDA10(func_000FDA10(r, 0), i)->n14;
        func_003D7B70(&self->a[i], n, 1);
        func_000DA540(&self->b[i], &self->a[i], func_000FDA10(r, 1));
    }
    s32 n = func_000FDA10(func_000FDA10(r, 0), i)->n14;
    func_003D7B70(&self->a[i], n, 0);
    func_000DA540(&self->b[i], &self->a[i], func_000FDA10(r, 1));
    for (i = 0; i < 2; i++) {
        A28* c = &self->c[i];
        func_003D7F10(c, &self->a[idx[i]], 1);
        func_003D8080(c, 0, func_000FDA10(func_000FDA10(r, 2), i)->n14);
        func_003D82B0(c, 0);
        func_003D83D0(c, 0.0f);
    }
}
