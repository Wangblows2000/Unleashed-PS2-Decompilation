#include "common.h"
struct G { char pad[0x35A8]; s32 v[1]; };
extern "C" G* func_00420340();
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" s32 D_007605CC[];
extern "C" s32 D_007605D0[];
extern "C" void func_003689E0(void* a, s32 i, s32 v) {
    if (!(i >= D_0076062C[0] && i <= D_00760630[0])) return;
    if (!(v >= D_007605CC[0] && v <= D_007605D0[0])) return;
    func_00420340()->v[i] = v;
}
