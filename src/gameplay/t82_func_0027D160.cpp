#include "common.h"
extern "C" u32 D_0075E240[];
extern "C" void func_0027D3B0(void*, s32, u32);
struct P_0027D160 { char pad[8]; u32 p8; };
struct S_0027D160 {
    char pad[0x20]; P_0027D160* p20;
    u8 b24, b25, b26, b27;
    char pad2[0x3C - 0x28]; u32 p3C; s32* p40; f32 f44;
    char pad3[0x54 - 0x48]; u32 p54;
};
extern "C" int func_0027D160(S_0027D160* s, f32 dt) {
    if (!s->b25) return 1;
    if (s->b26) return 1;
    s->f44 -= dt;
    u32 i = s->p54;
    if (i < s->p3C) {
        s32 found = -1;
        for (u32 j = 0; j < 6; j++) {
            if (s->p20->p8 & D_0075E240[j]) {
                found = j;
                break;
            }
        }
        if (found >= 0) func_0027D3B0(s, s->p40[i], D_0075E240[found]);
    }
    if (s->f44 < 0.0f) {
        if (!s->b26) {
            s->b24 = 0;
            s->b27 = 1;
            s->f44 = 0.2f;
        }
        return 1;
    }
    return 0;
}
