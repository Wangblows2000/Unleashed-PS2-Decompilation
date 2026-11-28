#include "common.h"
struct S14Self { char pad[0x114]; void* f114; };
extern "C" s32 func_00182E50(void*);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_00872F28;
extern "C" f32 func_001DFDB0(S14Self* self) {
    if (func_00182E50(self)) {
        s32 i;
        f32 f;
        if (func_00167510(self->f114, &i, &f, 0xC0)) return f * func_00167660(i);
        return D_00872F28;
    } else {
        s32 i;
        f32 f;
        if (func_00167510(self->f114, &i, &f, 0xC9)) return f * func_00167660(i);
        return D_00872F28;
    }
}
