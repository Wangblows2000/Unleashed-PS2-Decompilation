#include "common.h"
struct G { char pad[0x369C]; s32 a; s32 b; };
extern "C" G* func_00420340();
extern "C" s32 D_007604E8[];
extern "C" s32 D_007604EC[];
extern "C" s32 D_007604F4[];
extern "C" s32 D_007604F8[];
extern "C" void func_0036C240(void* p, s32 i, s32 v) {
    if (!(i >= D_007604E8[0] && i <= D_007604EC[0])) return;
    if (!(v >= D_007604F4[0] && v <= D_007604F8[0])) return;
    func_00420340()->a = i;
    func_00420340()->b = v;
}
