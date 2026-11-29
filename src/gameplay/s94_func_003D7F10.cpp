#include "common.h"
extern "C" {
void* func_000D6550(s32 n, s32 a, s32 b, s32 c);
s32 func_003D7D90(void* p);
}
struct S94O { char pad[4]; void* f4; s32* f8; void* fC; void* f10; u16 f14; u16 f16; u16 f18; };
extern "C" void func_003D7F10(S94O* self, void* a, u16 n) {
    self->f14 = n;
    self->f16 = 0;
    self->f18 = 0;
    self->f8 = (s32*)func_000D6550(self->f14 << 2, 0, 0, 0);
    for (u32 i = 0; i < self->f14; i++) self->f8[i] = 0;
    self->f4 = a;
    self->fC = func_000D6550(func_003D7D90(a) * 3 << 4, 0, 0, 0);
    self->f10 = func_000D6550(func_003D7D90(self->f4) * 3 << 4, 0, 0, 0);
}
