#include "common.h"
struct S14Self { char pad[0x114]; void* f114; };
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" void func_001D93F0(void*, f32);
extern f32 D_00872F28;
extern "C" void func_001D9240(S14Self* self, u32 n) {
    s32 i;
    f32 f;
    f32 r;
    if (func_00167510(self->f114, &i, &f, 0xAB)) r = f * func_00167660(i);
    else r = D_00872F28;
    func_001D93F0(self, (f32)n * r);
}
