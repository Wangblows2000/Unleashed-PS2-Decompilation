#include "common.h"
struct S14Self { char pad[0x114]; void* f114; char pad2[0xE08 - 0x118]; u32 fE08; };
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_00872F28;
extern "C" f32 func_001D9470(S14Self* self) {
    s32 i;
    f32 f;
    f32 r;
    if (func_00167510(self->f114, &i, &f, 0x134)) r = f * func_00167660(i);
    else r = D_00872F28;
    return (f32)self->fE08 * r;
}
