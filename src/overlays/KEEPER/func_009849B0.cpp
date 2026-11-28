#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" f32 func_001F94F0(void*, void*);
extern u8 D_0086FC70[];
extern u8 D_007C2DD0[];
extern "C" void func_009849B0(u8* r, u8* p) {
    f32 best = (f32)100000;
    u32 i = 0;
    s32 idx = -1;
    for (; i < 2; i++) {
        f32 d = func_001F94F0(p + 0x1190, p + i * 16 + 0xAB0);
        if (d <= best) {
            best = d;
            idx = i;
        }
    }
    if (idx >= 0) {
        *(void**)(r + 0xC) = D_0086FC70;
        func_001F9760(r, p + idx * 16 + 0xAB0);
    } else {
        *(void**)(r + 0xC) = D_0086FC70;
        func_001F9760(r, D_007C2DD0);
    }
}
