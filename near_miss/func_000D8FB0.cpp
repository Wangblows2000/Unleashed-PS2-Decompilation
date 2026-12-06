// near miss: 1/33, 60.0f constant scheduled first; original loads it last plus nop
#include "common.h"
extern "C" s32 D_0087C32C[];
extern "C" f32 D_0087006C;
extern "C" f32 D_008709A8, D_008709AC, D_008709B0, D_008709B4;
extern "C" u8 D_00877570[];
extern "C" u8 D_008776C0[];
extern "C" void func_0029D540(void* p);
extern "C" void func_0029D710(void* p, s32 b, f32 x, f32 y);
extern "C" void func_000DF4C0(void* p);
extern "C" void func_0029E810(void);

extern "C" void func_000D8FB0(void) {
    f32 r = 60.0f / (f32)D_0087C32C[0];
    D_008709B4 = D_0087006C * r;
    D_008709B0 = r;
    D_008709AC = r;
    D_008709A8 = r;
    func_0029D540(D_00877570);
    func_0029D710(D_00877570, 0, 30.0f, 0.0f);
    func_000DF4C0(D_008776C0);
    func_0029E810();
}
