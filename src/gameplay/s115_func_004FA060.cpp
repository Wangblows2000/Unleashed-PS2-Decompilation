#include "common.h"
struct S004FA060 {
    s32 f0; s32 f4; s32 f8; char padC[0x8C - 0xC]; s32 f8C; s32 f90; char pad2[0xA4 - 0x94];
    s32 (S004FA060::*fA4)(s32);
    s32 func_004FA120(s32);
};
extern "C" s32 func_004FA220(S004FA060*);
extern "C" s32 func_004FA3E0(S004FA060*);
extern "C" s32 func_0068C8F0(s32, s32);
extern "C" s32 func_004FA480(S004FA060*, s32, u8*);
extern "C" s32 func_004FA060(S004FA060* s, u8 a3) {
    u8 loc = a3;
    if (func_004FA220(s)) return 0;
    if (s->f90 == 0x10) {
        if (!func_004FA3E0(s)) return 1;
    } else {
        s->f8C = 0;
    }
    s32 r;
    do {
        r = func_0068C8F0(s->f4, s->f8);
        s->fA4 = &S004FA060::func_004FA120;
    } while (func_004FA480(s, r, &loc));
    if (r < 0) return 1;
    return loc;
}
