#include "common.h"
struct E_003469E0 { char pad[8]; u32 x8; f32 xC; s32 x10; };
struct A_003469E0 {
    E_003469E0* p;
};
struct S_003469E0 {
    char pad[0xAC];
    u32 n;
    A_003469E0 arr;
    u32 Count() { return n; }
    A_003469E0* Arr() { return &arr; }
    E_003469E0& At(u32 i) { return Arr()->p[i]; }
};
extern "C" void func_003466E0(S_003469E0* self, s32 a, f32 f);
extern "C" void func_003469E0(S_003469E0* self, f32 f) {
    u32 i;
    for (i = 0; i < self->Count(); i++) {
        func_003466E0(self, self->At(i).x8, self->At(i).xC);
        self->At(i).xC += f;
    }
}
