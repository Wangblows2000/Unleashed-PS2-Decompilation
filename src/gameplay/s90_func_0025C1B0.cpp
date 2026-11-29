#include "common.h"
extern "C" f32 func_0025B510(void* a);
extern "C" void func_0025B4D0(void* a, f32 v);
extern u8 D_008730E0;
extern u8 D_008730E4;
extern f32 D_008707F4;
struct S90A { char pad[0xC]; void* c; };
struct S90B { char pad[0xC]; u32 w; u32 x; };
extern "C" void func_0025C1B0(S90A* a, S90B* b) {
    if (b->x & 0x8000) {
        if (!D_008730E0) {
            void* c = a->c;
            D_008730E0 = 1;
            f32 r = func_0025B510(c);
            func_0025B4D0(a->c, r - D_008707F4);
        } else {
            func_0025B4D0(a->c, func_0025B510(a->c) - 0.5f);
        }
    } else if (b->w & 0x8000) {
        D_008730E0 = 0;
    }
    if (b->x & 0x2000) {
        if (!D_008730E4) {
            void* c = a->c;
            D_008730E4 = 1;
            f32 r = func_0025B510(c);
            func_0025B4D0(a->c, D_008707F4 + r);
        } else {
            func_0025B4D0(a->c, 0.5f + func_0025B510(a->c));
        }
    } else if (b->w & 0x2000) {
        D_008730E4 = 0;
    }
    if (b->x & 8) func_0025B4D0(a->c, 1.0f);
}
