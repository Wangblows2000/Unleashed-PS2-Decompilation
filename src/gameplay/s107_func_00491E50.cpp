#include "common.h"
struct M10 { char b[16]; } __attribute__((aligned(16)));
struct Self { char pad[0x68]; f32 f68; };
extern "C" void* func_00164070(void* a);
extern "C" s32 func_0049CE00(void* a, s32 b);
extern "C" void* func_0042D1F0();
extern "C" void func_0042D560(void* a, s32 b);
extern "C" void func_0049CE10(void* a, s32 b, s32 c);
extern "C" f32* func_00164090(void* a);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_0016E760(void* a, void* b);
extern "C" void func_000D2760(void* d, s32 f);
extern s32 D_0087243C;
extern "C" void func_00491E50(Self* self) {
    M10 loc;
    void* s0 = func_00164070(self);
    if (func_0049CE00(s0, 0) == 0) {
        func_0042D560(func_0042D1F0(), 0x4D);
        func_0049CE10(s0, 0, 1);
    }
    f32 t = self->f68 + *func_00164090(self);
    self->f68 = t;
    if (!(t < 0.5f)) {
        func_000DCC90(&loc, (void*)D_0087243C);
        func_0016E760(s0, &loc);
        func_000D2760(&loc, -1);
    }
}
