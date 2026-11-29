#include "common.h"
struct G { char pad[0x30DC]; s32 v[0x6E]; };
extern "C" G* func_00420340();
extern "C" s32 D_007605E4[];
extern "C" s32 D_007605E8[];
extern "C" void func_0036CA30(void* a, u16 idx, s32 v) {
    if (!(idx >= 0 && idx <= 0x6D)) return;
    if (!(v >= D_007605E4[0] && v <= D_007605E8[0])) return;
    func_00420340()->v[idx] = v;
}
