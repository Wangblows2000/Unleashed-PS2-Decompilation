#include "common.h"
struct S14Self { char pad[0x114]; void* f114; char pad2[0xE0C - 0x118]; u8 fE0C; char pad3[3]; f32 fE10; f32 fE14; };
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_00872F28;
extern "C" void func_001D9E60(S14Self* self, u8* a, f32* b) {
    *a = self->fE0C;
    if (*a) {
        s32 i;
        f32 f;
        f32 r;
        if (func_00167510(self->f114, &i, &f, 0x134)) r = f * func_00167660(i);
        else r = D_00872F28;
        *b = self->fE14 / r;
    } else {
        *b = 0.0f;
    }
}
