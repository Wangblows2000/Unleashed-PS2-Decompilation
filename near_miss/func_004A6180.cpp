// near miss: 45/58, prologue: r->f14 read via $s1 not $a1, swc1 order
#include "common.h"

struct R_004A6180 {
    u8 pad[0x14];
    s32 f14;
    s32 f18;
};

extern "C" R_004A6180* func_000FDA10(void*, s32);
extern "C" void func_0039C850(void*, s32, s32, s32);
extern "C" void func_0039C910(void*, u32, s32, s32);

extern "C" void func_004A6180(u8* s, R_004A6180* r) {
    s32 tab[2] = {6, 7};
    func_0039C850(s + 0x840, 2, r->f14, 0);
    for (u32 i = 0; i < 2; i++) {
        s32 b;
        s32 k = tab[i];
        func_000FDA10(func_000FDA10(r, 2), k);
        b = func_000FDA10(func_000FDA10(r, 2), k)->f18;
        func_0039C910(s + 0x840, i, func_000FDA10(func_000FDA10(r, 2), k)->f14, b);
    }
}
