#include "common.h"
struct V3 { f32 x, y, z; };
struct E { V3 v; s32 w; };
struct S { char pad[0x68]; E* dst; };
extern "C" u32 D_008734B0;
extern "C" u32 D_00871D18;
extern "C" void func_003BC4A0(S* s, s32 unused, E* a, E* b) {
    u32 i = 0;
    u32 j = 0;
    for (; i < D_008734B0; i += 2, j++) {
        if (j < D_00871D18) {
            s->dst[i] = a[j];
            s->dst[i + 1] = b[j];
        } else {
            s->dst[i] = *a;
            s->dst[i + 1] = *b;
        }
    }
}
