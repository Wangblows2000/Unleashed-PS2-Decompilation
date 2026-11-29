#include "common.h"
struct E { s64 b; s64 a; char pad[0x160 - 0x10]; };
extern "C" E D_008A43D0[];
extern "C" s32 D_00872828;
extern "C" void func_0027FF10(void*);
extern "C" void func_005380D0(s32, s32);
static inline void set(s32 i, s32 v) {
    D_008A43D0[i].b = v ? 1 : 0;
    D_008A43D0[i].a = 0x45;
    func_005380D0(i, v);
}
extern "C" void func_004F6F00(void* p, u32* f) {
    func_0027FF10(p);
    if (!(*f & 1)) return;
    set(0, D_00872828);
    set(1, D_00872828);
}
